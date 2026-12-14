// GMBreath extension: the GML functions (declarations generated from spec.gmidl in code_gen/native). They check what they are given
// and change nothing when it is wrong. The recogniser is in src/core, microphone and thread in src/host.
#include "GMBreath_native.h"

#include "br_host.h"

#include <cmath>
#include <cstring>

using namespace breath;
using gm::wire::GMFunction;

#define GMBREATH_VERSION "1.0.0"

namespace
{

Host& host() { return Host::get(); }
State state()
{
    return host().with([](Engine& e) { return e.state(); });
}
int bad(const char* why) { return host().fail(kInvalidArgument, why); }

int calibrate(Engine::Task task, int vowel, double seconds)
{
    if (!(seconds > 0 && seconds <= 30))
        return bad("seconds go from above 0 to 30");
    if (!host().running())
        return host().fail(kNotRunning, "breath_start first, and wait for the event Started");
    if (!host().with([&](Engine& e) { return e.calibrate(task, vowel, seconds); }))
        return host().fail(kBusy, "a calibration is running: wait for the event Calibrated");
    return host().ok();
}

int feed(const gm::wire::GMBuffer& b, int offset, int count, int rate, int format, bool reference)
{
    if (format != 0 && format != 1)
        return bad("format: a BreathFormat");
    if (rate < 8000 || rate > 384000)
        return bad("rate goes from 8000 to 384000");
    const std::int64_t size = format == 0 ? 2 : 4;
    if (offset < 0 || count < 0 || offset + count * size > static_cast<std::int64_t>(b.length()))
        return bad("the buffer is not that long");
    if (count > 48000 * 60)
        return bad("at most 2880000 samples at once");
    const unsigned char* p = static_cast<const unsigned char*>(static_cast<const void*>(b.data())) + offset;
    std::vector<float> x(static_cast<std::size_t>(count));
    if (format == 0)
        for (std::size_t i = 0; i < x.size(); ++i)
        {
            std::int16_t v;
            std::memcpy(&v, p + i * 2, 2);
            x[i] = static_cast<float>(v) / 32768.0f;
        }
    else if (count > 0)
        std::memcpy(x.data(), p, x.size() * 4);
    return host().feed(x.data(), x.size(), rate, reference);
}

} // namespace

std::string breath_get_version() { return GMBREATH_VERSION; }
std::int32_t breath_permission() { return platformPermission(); }

std::int32_t breath_request_permission(const std::optional<GMFunction>& callback)
{
    const std::optional<GMFunction> kept = callback;
    platformRequestPermission([kept](bool granted) {
        if (kept)
            kept->call(granted);
    });
    return host().ok();
}

std::int32_t breath_start(const std::optional<gm_structs::BreathOptions>& options, const std::optional<GMFunction>& callback)
{
    const gm_structs::BreathOptions o = options.value_or(gm_structs::BreathOptions{});
    Host::Settings s;
    s.source = o.source ? static_cast<int>(*o.source) : kMicrophone;
    if (s.source < kMicrophone || s.source > kSimulation)
        return bad("source: a BreathSource");
    s.device = o.device.value_or("");
    s.gameSound = o.game_sound.value_or(true);
    host().stop();
    host().with([&](Engine& e) {
        const std::optional<bool> on[kDetectors] = {o.blow, o.claps, o.voice, o.sonar};
        for (int d = 0; d < kDetectors; ++d)
            if (on[d])
                e.enable(d, *on[d]);
        return 0;
    });
    const std::optional<GMFunction> kept = callback;
    return host().start(s, [kept](const Event& e) {
        if (!kept)
            return;
        gm_structs::BreathEvent q{};
        q.type = static_cast<gm_enums::BreathEventType>(e.type);
        q.value = e.value;
        q.duration = e.duration;
        q.count = e.count;
        q.vowel = e.vowel;
        q.name = e.name;
        q.time = std::max(0.0, e.time - e.age);
        q.age = e.age;
        kept->call(q);
    });
}

std::int32_t breath_stop()
{
    host().stop();
    return host().ok();
}
bool breath_is_running() { return host().running(); }
void breath_shutdown() { host().shutdown(); }
std::string breath_last_error() { return host().error(); }
std::int32_t breath_device_count() { return static_cast<std::int32_t>(host().devices(true).size()); }
std::string breath_device_name(std::int32_t index)
{
    const std::vector<std::string> names = host().devices(false);
    return index >= 0 && static_cast<std::size_t>(index) < names.size() ? names[static_cast<std::size_t>(index)] : "";
}

// ------------------------------------------------------------------------------------------------ settings

std::int32_t breath_enable(std::int32_t detector, bool on)
{
    if (detector < 0 || detector >= kDetectors)
        return bad("detector: a BreathDetector");
    host().with([&](Engine& e) {
        e.enable(detector, on);
        return 0;
    });
    return host().ok();
}

bool breath_is_enabled(std::int32_t detector)
{
    return detector >= 0 && detector < kDetectors && host().with([&](Engine& e) { return e.enabled(detector); });
}

std::int32_t breath_set_option(std::int32_t option, double value)
{
    if (option < 0 || option >= kOptions)
        return bad("option: a BreathOption");
    if (!std::isfinite(value))
        return bad("the value must be a number");
    if (optionClamp(option, value) != value)
        return bad("the value is too small or too large: see BreathOption");
    host().with([&](Engine& e) {
        e.set(option, value);
        return 0;
    });
    return host().ok();
}

double breath_get_option(std::int32_t option)
{
    return option < 0 || option >= kOptions ? 0 : host().with([&](Engine& e) { return e.get(option); });
}

// ------------------------------------------------------------------------------------------------ reading

double breath_axis(std::int32_t axis)
{
    const State s = state();
    switch (axis)
    {
    case 0: return s.blow;
    case 1: return s.loudness;
    case 2: return s.pitchAxis;
    case 3: return s.vowelX;
    case 4: return s.vowelY;
    case 5: return s.handPosition;
    case 6: return s.handSpeed;
    case 7: return host().running() ? std::min(1.0, std::max(0.0, (static_cast<double>(s.level) + 60) / 60)) : 0;
    default: return 0;
    }
}

gm_structs::BreathBlow breath_get_blow()
{
    const State s = state();
    gm_structs::BreathBlow r{};
    r.active = s.blowing;
    r.strength = s.blow;
    r.time = s.blowTime;
    r.wind = s.wind;
    return r;
}

gm_structs::BreathClaps breath_get_claps()
{
    const State s = state();
    gm_structs::BreathClaps r{};
    r.count = s.claps;
    r.total = s.clapTotal;
    r.strength = s.clapStrength;
    r.tempo = s.tempo;
    r.since = s.clapTotal > 0 ? static_cast<double>(s.clapSince) : -1;
    return r;
}

gm_structs::BreathVoice breath_get_voice()
{
    const State s = state();
    gm_structs::BreathVoice r{};
    r.active = s.voiced;
    r.pitch = s.pitch;
    r.note = s.note;
    r.pitch_axis = s.pitchAxis;
    r.loudness = s.loudness;
    r.vowel = s.vowel;
    r.sure = s.vowelSure;
    r.steady = s.steady;
    r.x = s.vowelX;
    r.y = s.vowelY;
    r.time = s.voiceTime;
    r.a = s.vowels[0];
    r.e = s.vowels[1];
    r.i = s.vowels[2];
    r.o = s.vowels[3];
    r.u = s.vowels[4];
    return r;
}

gm_structs::BreathHand breath_get_hand()
{
    const State s = state();
    gm_structs::BreathHand r{};
    r.ready = s.sonar == 2;
    r.unavailable = s.sonar == 3;
    r.moving = s.handMoving;
    r.speed = s.handSpeed;
    r.travel = s.handTravel;
    r.position = s.handPosition;
    r.signal = s.sonarSignal;
    return r;
}

gm_structs::BreathInfo breath_get_info()
{
    const Host::Info i = host().info();
    const State s = state();
    gm_structs::BreathInfo r{};
    r.running = i.running;
    r.source = i.source;
    r.device = i.device;
    r.rate = i.rate;
    r.time = s.time;
    r.level = s.level;
    r.noise = s.noise;
    r.echo = s.echo;
    r.game_sound = i.gameSound;
    r.clipping = s.clipping;
    r.ready = s.settled;
    r.ignoring = s.ignoring;
    r.calibrating = i.calibrating;
    r.load = i.load;
    r.lost = i.lost;
    return r;
}

// ------------------------------------------------------------------------------------------------ room and player

std::int32_t breath_calibrate(double seconds) { return calibrate(Engine::kRoom, -1, seconds); }
std::int32_t breath_calibrate_vowel(std::int32_t vowel, double seconds)
{
    if (vowel < 0 || vowel >= kVowels)
        return bad("vowel: BreathVowel.A, E, I, O or U");
    return calibrate(Engine::kVowelTask, vowel, seconds);
}
std::int32_t breath_calibrate_blow(double seconds) { return calibrate(Engine::kBlowTask, -1, seconds); }
std::int32_t breath_calibrate_cancel()
{
    host().with([](Engine& e) {
        e.cancelCalibration();
        return 0;
    });
    return host().ok();
}
std::string breath_calibration_save() { return host().saveCalibration(); }
std::int32_t breath_calibration_load(std::string_view text) { return host().loadCalibration(std::string(text)) ? host().ok() : bad("this is no text of breath_calibration_save"); }
std::int32_t breath_calibration_reset()
{
    host().with([](Engine& e) {
        e.setCalibration(Calibration{});
        return 0;
    });
    return host().ok();
}

std::int32_t breath_ignore(double seconds)
{
    if (!(seconds >= 0 && seconds <= 600))
        return bad("seconds go from 0 to 600");
    host().with([&](Engine& e) {
        e.ignore(seconds);
        return 0;
    });
    return host().ok();
}

std::int32_t breath_clap_pattern_add(std::string_view name, std::string_view pattern)
{
    if (name.empty())
        return bad("the pattern needs a name");
    std::string error;
    if (!host().with([&](Engine& e) { return e.addPattern(std::string(name), std::string(pattern), error); }))
        return bad(error.c_str());
    return host().ok();
}
bool breath_clap_pattern_remove(std::string_view name)
{
    return host().with([&](Engine& e) { return e.removePattern(std::string(name)); });
}
std::int32_t breath_clap_pattern_clear()
{
    host().with([](Engine& e) {
        e.clearPatterns();
        return 0;
    });
    return host().ok();
}

// ------------------------------------------------------------------------------------------------ sound from elsewhere

std::int32_t breath_feed(gm::wire::GMBuffer samples, std::int32_t offset, std::int32_t count, std::int32_t rate, std::int32_t format) { return feed(samples, offset, count, rate, format, false); }
std::int32_t breath_feed_reference(gm::wire::GMBuffer samples, std::int32_t offset, std::int32_t count, std::int32_t rate, std::int32_t format) { return feed(samples, offset, count, rate, format, true); }

std::int32_t breath_simulate(const gm_structs::BreathSimulated& q)
{
    Made m;
    m.sound = static_cast<int>(q.sound);
    if (m.sound < 0 || m.sound >= kSounds)
        return bad("sound: a BreathSound");
    const double f = q.pitch.value_or(0);
    m.seconds = q.seconds.value_or(m.sound == kClapping ? 0.07 : 1);
    m.strength = q.strength.value_or(0.6);
    m.pitch = f;
    m.vowel = q.vowel ? static_cast<int>(*q.vowel) : 0;
    m.mouth = q.mouth.value_or(1);
    m.speakers = q.speakers.value_or(false);
    if (!(m.seconds > 0 && m.seconds <= 120 && m.strength >= 0 && m.strength <= 1 && f >= 0 && f <= 2000 && m.mouth >= 0.8 && m.mouth <= 1.6) || m.vowel < 0 || m.vowel >= kVowels)
        return bad("seconds above 0 to 120, strength 0 to 1, pitch 0 to 2000, mouth 0.8 to 1.6, vowel: A, E, I, O or U");
    return host().simulate(m);
}
std::int32_t breath_simulate_room(double noise, bool sonar)
{
    if (!(noise >= -100 && noise <= -20))
        return bad("noise goes from -100 to -20 dB");
    return host().room(noise, sonar);
}
std::int32_t breath_simulate_run(double seconds)
{
    if (!(seconds >= 0 && seconds <= 120))
        return bad("seconds go from 0 to 120");
    return host().run(seconds);
}
double breath_pending() { return host().pending(); }
