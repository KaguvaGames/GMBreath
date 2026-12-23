#include "br_air.h"
#include "br_math.h"

#include <algorithm>
#include <cmath>

namespace breath
{
namespace
{

constexpr double kTwoPi = 2 * kPi;

struct Low // 6 dB an octave
{
    double k, y = 0;
    explicit Low(double hz) : k(1 - std::exp(-kTwoPi * hz / kRate)) {}
    double run(double x) { return y += (x - y) * k; }
};
struct Reson // a mouth's resonance, 1 at 0 Hz
{
    double a = 0, b = 0, c = 0, y1 = 0, y2 = 0;
    void tune(double f, double width)
    {
        c = -std::exp(-kTwoPi * width / kRate);
        b = 2 * std::exp(-kPi * width / kRate) * std::cos(kTwoPi * f / kRate);
        a = 1 - b - c;
    }
    double run(double x)
    {
        const double y = a * x + b * y1 + c * y2;
        y2 = y1;
        return y1 = y;
    }
};

double gainOf(double strength) { return std::pow(10.0, (-45 + 37 * std::min(1.0, std::max(0.0, strength))) / 20); } // RMS
double ramp(double t, double in, double total, double out) { return std::min(1.0, std::max(0.0, std::min(t / in, (total - t) / out))); }

// Men's vowels of Spanish; a, e, i, o, u
constexpr double kMouth[kVowels][3] = {{750, 1270, 2480}, {470, 1880, 2560}, {300, 2240, 2960}, {490, 910, 2440}, {335, 730, 2320}};

// A throat: pulses, and the air that goes through
struct Voice
{
    Random& r;
    double phase = 0, wobble = 0, last = 0;
    Reson f[5];
    Low breath{3000};
    explicit Voice(Random& random) : r(random) {}
    void shape(double f1, double f2, double f3, double mouth)
    {
        f[0].tune(f1 * mouth, 65);
        f[1].tune(f2 * mouth, 90);
        f[2].tune(f3 * mouth, 130);
        f[3].tune(3450 * mouth, 190);
        f[4].tune(4350 * mouth, 260);
    }
    double run(double pitch, double loud)
    {
        phase += pitch / kRate * (1 + wobble);
        if (phase >= 1)
        {
            phase -= 1;
            wobble = r.both() * 0.008;
        }
        // Rosenberg's glottal pulse: opens slowly, closes fast
        double g = 0;
        if (phase < 0.42)
            g = 0.5 * (1 - std::cos(kPi * phase / 0.42));
        else if (phase < 0.58)
            g = std::cos(kPi / 2 * (phase - 0.42) / 0.16);
        double x = (g + breath.run(r.bell()) * 0.012) * loud;
        for (Reson& q : f)
            x = q.run(x);
        const double y = x - last; // away from the lips
        last = x;
        return y * 14;
    }
};

void level(std::vector<float>& x, double rms)
{
    double sum = 0;
    std::size_t n = 0;
    for (const float v : x)
        if (std::fabs(v) > 1e-5f)
        {
            sum += static_cast<double>(v) * v;
            ++n;
        }
    const double k = n ? rms / std::sqrt(sum / static_cast<double>(n)) : 0;
    for (float& v : x)
        v = static_cast<float>(std::tanh(v * k));
}

void clapAt(std::vector<float>& x, std::size_t from, double loud, double hall, Random& r, bool close = false)
{
    Reson a, b;
    a.tune(1100 + 900 * r.next(), 900);
    b.tune(2600 + 1200 * r.next(), 1600);
    const double second = 0.0012 + 0.002 * r.next(), third = second + 0.0015 + 0.002 * r.next();
    const double room = 0.03 + 0.02 * r.next() + 0.035 * hall, fast = 0.0035 + 0.002 * r.next();
    for (std::size_t i = 0; i < kRate / 4 && from + i < x.size(); ++i)
    {
        const double t = static_cast<double>(i) / kRate;
        double e = std::exp(-t / fast);
        if (t > second && !close)
            e += 0.7 * std::exp(-(t - second) / fast);
        if (t > third && !close)
            e += 0.8 * std::exp(-(t - third) / fast);
        e += (close ? 0.07 : 0.055 + 0.065 * hall) * std::exp(-t / room);
        const double n = r.bell() * e * std::min(1.0, t / 0.0002);
        x[from + i] += static_cast<float>((a.run(n) * 9 + (b.run(n) - n * 0.1) * 5 + n * 0.35) * loud);
    }
}

} // namespace

std::vector<float> makeSound(const Made& m, std::uint32_t seed)
{
    const std::size_t n = static_cast<std::size_t>(std::min(600.0, std::max(0.0, m.seconds)) * kRate);
    std::vector<float> x(n);
    Random r(seed * 2654435761u + 12345u + static_cast<std::uint32_t>(m.sound) * 977u);
    for (int i = 0; i < 8; ++i)
        r.next();
    const double gain = gainOf(m.strength);
    switch (m.sound)
    {
    case kBlowing:
    {
        Low rumble(260), rumble2(900), hiss(5200), flutter(9);
        for (std::size_t i = 0; i < n; ++i)
        {
            const double t = static_cast<double>(i) / kRate, w = r.bell();
            const double shape = rumble.run(w) * 3.2 + rumble2.run(r.bell()) * 1.1 + hiss.run(r.bell()) * 0.16;
            const double f = 1 + 14 * flutter.run(r.bell());
            x[i] = static_cast<float>(shape * std::max(0.2, f) * ramp(t, 0.05, m.seconds, 0.08));
        }
        level(x, gain);
        break;
    }
    case kWindy:
    {
        Low a(110), b(140), gust(0.8);
        for (std::size_t i = 0; i < n; ++i)
        {
            const double g = std::fabs(gust.run(r.bell())) * 160;
            x[i] = static_cast<float>(b.run(a.run(r.bell())) * g * ramp(static_cast<double>(i) / kRate, 0.6, m.seconds, 0.4));
        }
        level(x, gain);
        break;
    }
    case kShh:
    {
        Reson a;
        a.tune(3300, 1800);
        Low cut(1500);
        for (std::size_t i = 0; i < n; ++i)
        {
            const double v = a.run(r.bell());
            x[i] = static_cast<float>((v - cut.run(v)) * ramp(static_cast<double>(i) / kRate, 0.04, m.seconds, 0.06));
        }
        level(x, gain);
        break;
    }
    case kFan:
    {
        Low a(500), b(3000);
        for (std::size_t i = 0; i < n; ++i)
        {
            const double t = static_cast<double>(i) / kRate;
            x[i] = static_cast<float>((a.run(r.bell()) + b.run(r.bell()) * 0.3 + 0.02 * std::sin(kTwoPi * 100 * t)) * ramp(t, 0.8, m.seconds, 0.5));
        }
        level(x, gain);
        break;
    }
    case kClapping:
    {
        const double gap = 60 / (m.pitch > 0 ? m.pitch : 120);
        for (double t = 0.02; t < std::max(0.03, m.seconds - 0.05); t += gap)
            clapAt(x, static_cast<std::size_t>(t * kRate), m.close ? gain * 1.5 : gain * 9, m.hall, r, m.close);
        for (float& v : x)
            v = std::tanh(v);
        break;
    }
    case kApplause:
        for (double t = 0; t < m.seconds; t += -std::log(r.next() + 1e-9) / 70)
            clapAt(x, static_cast<std::size_t>(t * kRate), 0.3 + r.next(), m.hall, r);
        level(x, gain);
        break;
    case kKnock:
        for (double at0 = 0.02; at0 < m.seconds; at0 += 0.35)
            for (std::size_t i = static_cast<std::size_t>(at0 * kRate); i < n; ++i)
            {
                const double t = static_cast<double>(i) / kRate - at0;
                if (t > 0.3)
                    break;
                x[i] += static_cast<float>(gain * 4 * (std::sin(kTwoPi * 115 * t) * std::exp(-t / 0.03) + 0.5 * std::sin(kTwoPi * 340 * t) * std::exp(-t / 0.012) + 0.1 * r.bell() * std::exp(-t / 0.002)));
            }
        break;
    case kClick:
        for (double at0 = 0.02; at0 < m.seconds; at0 += 0.14 + 0.1 * r.next())
            for (std::size_t i = static_cast<std::size_t>(at0 * kRate); i < n; ++i)
            {
                const double t = static_cast<double>(i) / kRate - at0;
                if (t > 0.02)
                    break;
                x[i] += static_cast<float>(gain * 3 * r.bell() * std::exp(-t / 0.0004));
            }
        break;
    case kSinging:
    {
        Voice v(r);
        const double f0 = m.pitch > 0 ? m.pitch : 130 * std::pow(m.mouth, 2.2);
        const double* f = kMouth[std::min(kVowels - 1, std::max(0, m.vowel))];
        v.shape(f[0], f[1], f[2], m.mouth);
        for (std::size_t i = 0; i < n; ++i)
        {
            const double t = static_cast<double>(i) / kRate;
            x[i] = static_cast<float>(v.run(f0 * (1 + 0.012 * std::sin(kTwoPi * 5.3 * t)), ramp(t, 0.05, m.seconds, 0.08)));
        }
        level(x, gain);
        break;
    }
    case kTalking:
    {
        // syllables: a consonant (a stop, a hiss, or none) and a vowel that glides into the next one
        Voice v(r);
        Reson hiss;
        Low soft(400);
        const double base = m.pitch > 0 ? m.pitch : 125 * std::pow(m.mouth, 2.2);
        const double* from = kMouth[1];
        std::size_t i = 0;
        double phrase = 0;
        while (i < n)
        {
            const double* to = kMouth[static_cast<std::size_t>(r.next() * 4.999)];
            const int kind = static_cast<int>(r.next() * 4);
            if (kind == 0) // p t k
            {
                i += static_cast<std::size_t>((0.04 + 0.04 * r.next()) * kRate);
                hiss.tune(900 + 3000 * r.next(), 1500);
                for (std::size_t k = 0; k < kRate / 50 && i < n; ++k, ++i)
                    x[i] += static_cast<float>(hiss.run(r.bell()) * 0.9 * std::exp(-static_cast<double>(k) / 250));
            }
            else if (kind == 1) // s sh f
            {
                hiss.tune(2800 + 3500 * r.next(), 1500);
                const std::size_t l = static_cast<std::size_t>((0.07 + 0.09 * r.next()) * kRate);
                for (std::size_t k = 0; k < l && i < n; ++k, ++i)
                    x[i] += static_cast<float>((hiss.run(r.bell()) * 0.35 + soft.run(r.bell()) * 0.1) * std::sin(kPi * static_cast<double>(k) / static_cast<double>(l)));
            }
            const std::size_t l = static_cast<std::size_t>((0.09 + 0.11 * r.next()) * kRate);
            for (std::size_t k = 0; k < l && i < n; ++k, ++i)
            {
                const double u = static_cast<double>(k) / static_cast<double>(l), g = std::min(1.0, u * 2.5);
                if (k % 64 == 0)
                    v.shape(from[0] + (to[0] - from[0]) * g, from[1] + (to[1] - from[1]) * g, from[2] + (to[2] - from[2]) * g, m.mouth);
                x[i] += static_cast<float>(v.run(base * (1.15 - 0.12 * phrase + 0.08 * std::sin(kTwoPi * u)), std::min(1.0, std::min(u, 1 - u) * 8)));
            }
            from = to;
            phrase += 0.15;
            if (phrase > 2)
            {
                phrase = 0;
                i += static_cast<std::size_t>((0.25 + 0.4 * r.next()) * kRate);
            }
        }
        level(x, gain);
        break;
    }
    case kMusic:
    {
        // 112 beats a minute: bass, chords, a melody, bass drum, snare and hi-hat
        constexpr int chords[4][3] = {{57, 60, 64}, {53, 57, 60}, {48, 52, 55}, {55, 59, 62}};
        const double beat = 60 / 112.0;
        std::vector<double> phases(8);
        Low snare(3500);
        double lastNoise = 0;
        for (std::size_t i = 0; i < n; ++i)
        {
            const double t = static_cast<double>(i) / kRate, b = t / beat;
            const int bar = static_cast<int>(b / 4) % 4;
            const double in = b - std::floor(b), half = b * 2 - std::floor(b * 2);
            const auto note = [&](std::size_t k, double midi, double loud, double color) {
                phases[k] += 440 * std::pow(2, (midi - 69) / 12) / kRate;
                phases[k] -= std::floor(phases[k]);
                const double p = kTwoPi * phases[k];
                return loud * (std::sin(p) + color * std::sin(2 * p) + color * 0.6 * std::sin(3 * p) + color * 0.4 * std::sin(5 * p));
            };
            double v = note(0, chords[bar][0] - 24, 0.5 * std::exp(-in * 1.2), 0.5);
            for (std::size_t k = 0; k < 3; ++k)
                v += note(1 + k, chords[bar][k], 0.16, 0.4);
            v += note(4, chords[bar][static_cast<std::size_t>(b * 2) % 3] + 12, 0.28 * std::exp(-half * 1.5), 0.6);
            const double ti = in * beat;
            const int q = static_cast<int>(b) % 4;
            if (q % 2 == 0)
                v += 1.1 * std::sin(kTwoPi * (55 * ti + 4 * (1 - std::exp(-ti * 40)))) * std::exp(-ti / 0.09);
            else
                v += 0.75 * (snare.run(r.bell()) * 1.4 + 0.5 * std::sin(kTwoPi * 190 * ti)) * std::exp(-ti / 0.06);
            const double noise = r.bell();
            v += 0.12 * (noise - lastNoise) * std::exp(-half * beat / 2 / 0.02);
            lastNoise = noise;
            x[i] = static_cast<float>(v * ramp(t, 0.02, m.seconds, 0.05));
        }
        level(x, gain);
        break;
    }
    default: // quiet, and the hands: those are in the air, not a sound
        break;
    }
    return x;
}

// ------------------------------------------------------------------------------------------------ the air

void Air::reset()
{
    queue_.clear();
    rnd_ = Random(77);
    time_ = seen_ = n1_ = n2_ = echoLow_ = 0;
    distance_ = 30;
    std::fill(delay_.begin(), delay_.end(), 0.0f);
    delayAt_ = 0;
}

void Air::add(const Made& m, std::uint32_t seed)
{
    Waiting w;
    w.made = m;
    w.length = static_cast<std::size_t>(std::min(600.0, std::max(0.0, m.seconds)) * kRate);
    if (m.sound != kQuiet && m.sound != kHandComes && m.sound != kHandGoes)
        w.x = makeSound(m, seed);
    queue_.push_back(std::move(w));
}

double Air::waiting() const
{
    std::size_t n = 0;
    for (const Waiting& w : queue_)
        n += w.length - w.at;
    return static_cast<double>(n) / kRate;
}

void Air::render(float* mic, float* reference, int n, double toneVolume, double toneBase)
{
    const double quiet = std::pow(10.0, room / 20), white0 = std::pow(10.0, hiss / 20), back = std::pow(10.0, echo / 20);
    const double way = std::pow(10.0, straight / 20) * toneVolume / kTones, mirror = std::pow(10.0, hand / 20);
    for (int i = 0; i < n; ++i)
    {
        double direct = 0, speaker = 0;
        bool there = false;
        while (!queue_.empty() && queue_.front().at >= queue_.front().length)
            queue_.pop_front();
        if (!queue_.empty())
        {
            Waiting& w = queue_.front();
            const double u = static_cast<double>(w.at) / static_cast<double>(w.length);
            if (w.made.sound == kHandComes || w.made.sound == kHandGoes)
            {
                // 30 cm to 8 cm, faster in the middle
                const double s = 0.5 - 0.5 * std::cos(kPi * u);
                distance_ = w.made.sound == kHandComes ? 30 - 22 * s : 8 + 22 * s;
                there = true;
            }
            else if (!w.x.empty())
                (w.made.speakers ? speaker : direct) = w.x[w.at];
            ++w.at;
        }
        // pink-ish noise of the room and the microphone
        const double white = rnd_.bell();
        n1_ += (white - n1_) * 0.05;
        n2_ += (n1_ - n2_) * 0.3; // hardly any of it is high
        double v = direct + quiet * n2_ * 5 + white * white0;
        // the speakers: 45 ms later, duller, with a reflection
        delay_[delayAt_] = static_cast<float>(speaker);
        const double first = delay_[(delayAt_ + delay_.size() - 2160) % delay_.size()], second = delay_[(delayAt_ + delay_.size() - 3100) % delay_.size()];
        echoLow_ += (first + 0.35 * second - echoLow_) * 0.45;
        v += echoLow_ * back;
        delayAt_ = (delayAt_ + 1) % delay_.size();
        // the sonar's tones: straight, from the walls, and from the hand
        seen_ += ((there ? 1 : 0) - seen_) * 0.002;
        if (toneVolume > 0)
        {
            const double t = time_ / kRate * (1 + drift * 1e-6);
            const double size = mirror * (15 / distance_) * (15 / distance_) * seen_;
            for (int k = 0; k < kTones; ++k)
            {
                const double w = kTwoPi * sonarFrequency(toneBase, k);
                const auto wave = [&](double cm) { return std::sin(std::fmod(w * (t - cm / 34300), kTwoPi)); };
                v += way * (wave(12) + 0.15 * wave(140) + 0.08 * wave(317) + size * wave(2 * distance_));
            }
        }
        time_ += 1;
        mic[i] = static_cast<float>(std::min(1.0, std::max(-1.0, v)));
        // a microphone's 16 bits
        mic[i] = std::round(mic[i] * 32767.0f) / 32767.0f;
        if (reference)
            reference[i] = static_cast<float>(speaker);
    }
}

} // namespace breath
