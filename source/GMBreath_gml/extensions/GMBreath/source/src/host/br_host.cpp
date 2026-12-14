#include "br_host.h"
#include "br_math.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace breath
{
namespace
{

double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
constexpr std::size_t kMost = kRate; // a second of sound may wait; from a real microphone more is thrown away
constexpr std::size_t kMostFed = static_cast<std::size_t>(kRate) * 120;

#ifdef __EMSCRIPTEN__
constexpr bool kThreads = false;
#else
constexpr bool kThreads = true;
#endif

} // namespace

Host& Host::get()
{
    static Host host;
    return host;
}

Host::~Host() { shutdown(); }

int Host::fail(int code, const std::string& why)
{
    const std::lock_guard<std::mutex> lock(mutex_);
    error_ = why;
    return code;
}

std::string Host::error()
{
    const std::lock_guard<std::mutex> lock(mutex_);
    return error_;
}

int Host::start(const Settings& s, std::function<void(const Event&)> listener)
{
    stop();
    {
        const std::lock_guard<std::mutex> lock(tellMutex_);
        listener_ = std::move(listener);
        extra_.clear();
    }
    with([&](Engine& e) {
        e.reset();
        air_.reset();
        air_.room = simulatedRoom_;
        air_.straight = simulatedSonar_ ? Air().straight : -110;
        stepped_ = false;
        clock_ = now();
        return 0;
    });
    {
        const std::lock_guard<std::mutex> lock(ringMutex_);
        mic_.clear();
        ref_.clear();
        micAt_ = refAt_ = 0;
        lost_ = 0;
        refSeen_ = 0;
        alive_ = false;
        zeros_ = reopened_ = 0;
        micIn_.start(kRate, kRate);
        refIn_.start(kRate, kRate);
    }
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        settings_ = s;
        want_ = true;
        retry_ = opening_ = asking_ = false;
        tries_ = 0;
        ++generation_;
        error_.clear();
        if (kThreads && !worker_.joinable())
        {
            quit_ = false;
            worker_ = std::thread([this] { work(); });
        }
    }
    if (s.source != kMicrophone)
        opened(s.source == kFeed ? "feed" : "simulation", kRate, s.source == kSimulation);
    wake();
    if (!kThreads)
        tick();
    return kOk;
}

int Host::stop()
{
    bool was;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        was = want_;
        if (!want_)
            return kOk;
        want_ = false;
        ++generation_;
    }
    closeNow();
    bool ran;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        ran = running_;
        running_ = opening_ = false;
    }
    // what goes on now ends with its event
    with([&](Engine& e) {
        for (int d = 0; d < kDetectors; ++d)
            if (e.enabled(d))
            {
                e.enable(d, false);
                e.enable(d, true);
            }
        e.cancelCalibration();
        return 0;
    });
    tell();
    if (was && ran)
        say(kStopped, "");
    return kOk;
}

void Host::shutdown()
{
    {
        const std::lock_guard<std::mutex> lock(tellMutex_);
        listener_ = nullptr; // the game ends: nobody listens any more
    }
    stop();
    std::thread t;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        quit_ = true;
        t.swap(worker_);
    }
    wake();
    if (t.joinable())
        t.join();
    const std::lock_guard<std::mutex> lock(deviceMutex_);
    device_.reset();
}

bool Host::running()
{
    const std::lock_guard<std::mutex> lock(mutex_);
    return running_;
}

bool Host::active()
{
    const std::lock_guard<std::mutex> lock(mutex_);
    return want_;
}

std::vector<std::string> Host::devices(bool refresh)
{
    if (refresh)
    {
        std::vector<std::string> names;
        {
            const std::lock_guard<std::mutex> lock(deviceMutex_);
            if (!device_)
                device_ = makeDevice();
            names = device_->names();
        }
        const std::lock_guard<std::mutex> lock(mutex_);
        names_ = std::move(names);
    }
    const std::lock_guard<std::mutex> lock(mutex_);
    return names_;
}

Host::Info Host::info()
{
    Info i;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        i.running = running_;
        i.gameSound = running_ && speakersToo_;
        i.source = settings_.source;
        i.rate = running_ ? rate_ : 0;
        i.device = running_ ? deviceName_ : "";
    }
    {
        const std::lock_guard<std::mutex> lock(ringMutex_);
        i.lost = lost_;
        if (i.source == kFeed)
            i.gameSound = refSeen_ > 0;
    }
    with([&](Engine& e) {
        i.calibrating = e.calibrating();
        i.load = load_;
        return 0;
    });
    return i;
}

// ------------------------------------------------------------------------------------------------ events

void Host::tell()
{
    const std::lock_guard<std::mutex> lock(tellMutex_);
    std::vector<Event> events = with([](Engine& e) { return e.takeEvents(); });
    for (Event& e : extra_)
        events.insert(e.type == kStopped || e.type == kFailed ? events.end() : events.begin(), std::move(e));
    extra_.clear();
    if (listener_)
        for (const Event& e : events)
            listener_(e);
}

void Host::say(int type, const std::string& name, double value)
{
    {
        const std::lock_guard<std::mutex> lock(tellMutex_);
        Event e;
        e.type = type;
        e.name = name;
        e.value = value;
        extra_.push_back(std::move(e));
    }
    tell();
}

// ------------------------------------------------------------------------------------------------ the device

void Host::opened(const std::string& name, int rate, bool speakersToo)
{
    bool first;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!want_)
            return;
        first = !running_;
        running_ = true;
        opening_ = false;
        tries_ = 0;
        deviceName_ = name;
        rate_ = rate;
        speakersToo_ = speakersToo;
        clock_ = now();
    }
    if (first)
        say(kStarted, name);
}

void Host::refused(const std::string& why)
{
    bool tell = false;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!want_)
            return;
        opening_ = false;
        error_ = why;
        if (running_ && ++tries_ < 120) // it was there before: a headset that is changed, a telephone call
        {
            retry_ = true;
            retryAt_ = now() + 1;
        }
        else
        {
            want_ = running_ = false;
            tell = true;
        }
    }
    if (tell)
        say(kFailed, why);
}

void Host::openNow()
{
    Settings s;
    int generation;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        s = settings_;
        generation = generation_;
        opening_ = true;
        retry_ = false;
    }
    std::string problem;
    {
        const std::lock_guard<std::mutex> lock(deviceMutex_);
        if (!device_)
            device_ = makeDevice();
        platformSession(true);
        toneVolume_ = 0;
        problem = device_->open(s.device, s.gameSound);
    }
    if (!problem.empty())
        refused(problem);
    bool stale;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        stale = generation != generation_ && !want_;
    }
    if (stale) // stopped while it opened
        closeNow();
}

void Host::closeNow()
{
    const std::lock_guard<std::mutex> lock(deviceMutex_);
    if (!device_)
        return;
    device_->tone(0, 0);
    toneVolume_ = 0;
    device_->close();
    platformSession(false);
}

void Host::heard(const float* x, std::size_t n, int rate)
{
    {
        const std::lock_guard<std::mutex> lock(ringMutex_);
        if (!alive_)
        {
            alive_ = std::any_of(x, x + n, [](float v) { return v != 0; });
            zeros_ += static_cast<double>(n) / rate;
        }
        if (micIn_.from() != rate)
            micIn_.start(rate, kRate);
        micIn_.push(x, n, mic_);
        if (mic_.size() - micAt_ > kMost)
        {
            const std::size_t more = mic_.size() - micAt_ - kMost / 2;
            micAt_ += more;
            lost_ += static_cast<int>(more);
        }
    }
    wake_.notify_one();
}

void Host::played(const float* x, std::size_t n, int rate)
{
    const std::lock_guard<std::mutex> lock(ringMutex_);
    if (refIn_.from() != rate)
        refIn_.start(rate, kRate);
    refIn_.push(x, n, ref_);
    ++refSeen_;
    // two clocks that are not quite the same: what is too old goes
    if (ref_.size() - refAt_ > kHop * 10)
        refAt_ = ref_.size() - kHop * 3;
}

int Host::feed(const float* x, std::size_t n, int rate, bool reference)
{
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!running_ || settings_.source != kFeed)
        {
            error_ = "breath_start with source: BreathSource.Feed first";
            return kNotRunning;
        }
    }
    {
        const std::lock_guard<std::mutex> lock(ringMutex_);
        std::vector<float>& to = reference ? ref_ : mic_;
        if (to.size() > kMostFed)
            return 0;
        Resampler& r = reference ? refIn_ : micIn_;
        if (r.from() != rate)
            r.start(rate, kRate);
        r.push(x, n, to);
        refSeen_ += reference;
    }
    wake();
    if (!kThreads)
        tick();
    return static_cast<int>(n);
}

// ------------------------------------------------------------------------------------------------ the work

void Host::wake() { wake_.notify_one(); }

void Host::work()
{
    for (;;)
    {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (quit_)
                return;
            wake_.wait_for(lock, std::chrono::milliseconds(want_ ? 5 : 200));
            if (quit_)
                return;
        }
        tick();
    }
}

void Host::hop(const float* mic, const float* reference)
{
    engine_.process(mic, reference);
}

void Host::tick()
{
    int source;
    bool open = false, ask = false, live;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        source = settings_.source;
        live = want_ && running_;
        if (want_ && source == kMicrophone && !opening_ && (!running_ || (retry_ && now() >= retryAt_)))
        {
            const int allowed = platformPermission();
            if (allowed == kDenied)
                ask = open = true;
            else if (allowed == kGranted)
                open = true;
            else if (!asking_)
                ask = asking_ = true;
        }
    }
    if (ask && open)
    {
        refused("the player does not allow the microphone");
        return;
    }
    if (open)
        openNow();
    else if (ask)
        platformRequestPermission([this](bool granted) {
            {
                const std::lock_guard<std::mutex> lock(mutex_);
                asking_ = false;
            }
            if (!granted)
                refused("the player does not allow the microphone");
            wake();
        });
    if (!live)
        return;

    if (source == kMicrophone)
    {
        double volume = 0, frequency = 0;
        with([&](Engine& e) {
            volume = e.enabled(kSonar) ? e.get(kSonarVolume) : 0;
            frequency = e.get(kSonarFrequency);
            return 0;
        });
        bool gone = false, dead = false;
        {
            const std::lock_guard<std::mutex> lock(deviceMutex_);
            if (device_ && (volume != toneVolume_ || frequency != toneFrequency_))
            {
                toneVolume_ = volume;
                toneFrequency_ = frequency;
                device_->tone(volume, frequency);
            }
            gone = device_ && device_->lost();
#ifndef __EMSCRIPTEN__
            // PipeWire opens a microphone now and then (about 1 of 7, on a virtual one) that gives only zeros, though it is linked.
            // Opened again it mostly gives sound. One that is switched off gives zeros too, and Bluetooth needs a while: so four
            // times, with longer waits, then it stays as it is
            {
                const std::lock_guard<std::mutex> ring(ringMutex_);
                if (gone)
                {
                    alive_ = false;
                    zeros_ = reopened_ = 0;
                }
                dead = device_ && !gone && !alive_ && zeros_ > 1 + 0.5 * reopened_ && reopened_ < 4;
                if (dead)
                {
                    ++reopened_;
                    zeros_ = 0;
                }
            }
#endif
            if (gone || dead)
                device_->close();
        }
        if (gone || dead)
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            retry_ = true;
            retryAt_ = now() + (dead ? 0.0 : 0.3);
        }
    }

    if (source == kSimulation)
    {
        with([&](Engine& e) {
            if (stepped_)
                return 0;
            const double t = now();
            if (t - clock_ > 1)
                clock_ = t - 1;
            while (t - clock_ >= 0.01)
            {
                clock_ += 0.01;
                float mic[kHop], ref[kHop];
                air_.render(mic, ref, kHop, e.enabled(kSonar) ? e.get(kSonarVolume) : 0, e.get(kSonarFrequency));
                hop(mic, ref);
            }
            return 0;
        });
        tell();
        return;
    }

    // a turn does not last forever: at most 2 s of sound at once
    const double began = now();
    int done = 0;
    for (; done < 200; ++done)
    {
        float mic[kHop], ref[kHop];
        bool withRef;
        {
            const std::lock_guard<std::mutex> lock(ringMutex_);
            if (mic_.size() - micAt_ < kHop)
                break;
            std::copy_n(mic_.begin() + static_cast<std::ptrdiff_t>(micAt_), kHop, mic);
            micAt_ += kHop;
            if (micAt_ > 48000)
            {
                mic_.erase(mic_.begin(), mic_.begin() + static_cast<std::ptrdiff_t>(micAt_));
                micAt_ = 0;
            }
            withRef = refSeen_ > 0;
            if (withRef && ref_.size() - refAt_ >= kHop)
            {
                std::copy_n(ref_.begin() + static_cast<std::ptrdiff_t>(refAt_), kHop, ref);
                refAt_ += kHop;
                if (refAt_ > 48000)
                {
                    ref_.erase(ref_.begin(), ref_.begin() + static_cast<std::ptrdiff_t>(refAt_));
                    refAt_ = 0;
                }
            }
            else
                std::fill_n(ref, kHop, 0.0f); // the speakers are silent
        }
        with([&](Engine&) {
            hop(mic, withRef ? ref : nullptr);
            return 0;
        });
    }
    if (done)
    {
        const double part = (now() - began) / (done * 0.01);
        with([&](Engine&) {
            load_ += (part - load_) * std::min(1.0, done * 0.02);
            return 0;
        });
    }
    tell();
}

// ------------------------------------------------------------------------------------------------ the made-up room

int Host::simulate(const Made& m)
{
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!running_ || settings_.source != kSimulation)
        {
            error_ = "breath_start with source: BreathSource.Simulation first";
            return kNotRunning;
        }
    }
    with([&](Engine& e) {
        static std::uint32_t seed = 0;
        if (e.state().time < 0.011)
            seed = 0;
        air_.add(m, ++seed);
        return 0;
    });
    return kOk;
}

int Host::room(double noise, bool sonar)
{
    with([&](Engine&) {
        simulatedRoom_ = noise;
        simulatedSonar_ = sonar;
        air_.room = noise;
        air_.straight = sonar ? Air().straight : -110;
        return 0;
    });
    return kOk;
}

int Host::run(double seconds)
{
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!running_ || settings_.source != kSimulation)
        {
            error_ = "breath_start with source: BreathSource.Simulation first";
            return kNotRunning;
        }
    }
    with([&](Engine& e) {
        stepped_ = true;
        for (int i = static_cast<int>(std::lround(seconds * 100)); i > 0; --i)
        {
            float mic[kHop], ref[kHop];
            air_.render(mic, ref, kHop, e.enabled(kSonar) ? e.get(kSonarVolume) : 0, e.get(kSonarFrequency));
            hop(mic, ref);
        }
        return 0;
    });
    tell();
    return kOk;
}

double Host::pending()
{
    int source;
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        source = settings_.source;
    }
    if (source == kSimulation)
        return with([&](Engine&) { return air_.waiting(); });
    const std::lock_guard<std::mutex> lock(ringMutex_);
    const std::size_t n = mic_.size() - micAt_;
    return n < kHop ? 0 : static_cast<double>(n) / kRate;
}

// ------------------------------------------------------------------------------------------------ what was learnt

std::string Host::saveCalibration()
{
    return with([](Engine& e) {
        const Calibration& c = e.calibration();
        std::string s;
        char b[64];
        if (c.room)
        {
            s += "room";
            for (const float v : c.loud)
            {
                std::snprintf(b, sizeof b, " %.1f", static_cast<double>(db(v)));
                s += b;
            }
            s += ";";
        }
        if (c.blow)
        {
            std::snprintf(b, sizeof b, "blow %.1f;", static_cast<double>(c.blowFull));
            s += b;
        }
        for (std::size_t v = 0; v < kVowels; ++v)
            if (c.vowelSet[v])
            {
                std::snprintf(b, sizeof b, "%c %.3f %.3f;", "aeiou"[v], static_cast<double>(c.vowelX[v]), static_cast<double>(c.vowelY[v]));
                s += b;
            }
        return s.empty() ? s : "breath1;" + s;
    });
}

bool Host::loadCalibration(const std::string& text)
{
    if (text.rfind("breath1;", 0) != 0)
        return false;
    Calibration c;
    std::size_t at0 = 8;
    while (at0 < text.size())
    {
        const std::size_t end = text.find(';', at0);
        if (end == std::string::npos)
            return false;
        const std::string part = text.substr(at0, end - at0);
        at0 = end + 1;
        const std::size_t space = part.find(' ');
        if (space == std::string::npos)
            return false;
        const std::string what = part.substr(0, space);
        std::vector<float> v;
        const char* p = part.c_str() + space;
        for (;;)
        {
            char* after = nullptr;
            const double d = std::strtod(p, &after);
            if (after == p)
                break;
            if (!std::isfinite(d) || std::fabs(d) > 300)
                return false;
            v.push_back(static_cast<float>(d));
            p = after;
        }
        while (*p == ' ')
            ++p;
        if (*p)
            return false;
        const std::size_t vowel = what.size() == 1 ? std::string("aeiou").find(what) : std::string::npos;
        if (what == "room" && v.size() == kBands)
        {
            c.room = true;
            for (std::size_t b = 0; b < kBands; ++b)
                c.loud[b] = std::pow(10.0f, std::min(0.0f, v[b]) / 10);
        }
        else if (what == "blow" && v.size() == 1)
        {
            c.blow = true;
            c.blowFull = std::min(0.0f, std::max(-50.0f, v[0]));
        }
        else if (vowel != std::string::npos && v.size() == 2)
        {
            c.vowelSet[vowel] = true;
            c.vowelX[vowel] = std::min(2.0f, std::max(-2.0f, v[0]));
            c.vowelY[vowel] = std::min(2.0f, std::max(-2.0f, v[1]));
        }
        else
            return false;
    }
    with([&](Engine& e) {
        e.setCalibration(c);
        return 0;
    });
    return true;
}

} // namespace breath
