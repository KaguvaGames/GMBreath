#include "br_engine.h"
#include "br_math.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace breath
{
namespace
{

// Hz. Bands 1-6 are the rumble a breath makes on the microphone, 14-19 its hiss
constexpr float kEdges[kBands + 1] = {47, 94, 141, 188, 281, 375, 469, 563, 703, 844, 1031, 1266, 1547, 1875, 2297, 2813, 3422, 4172, 5109, 6234, 7594, 9281, 11344, 13828};

struct OptionInfo { double standard, lowest, highest; };
constexpr OptionInfo kOption[kOptions] = {
    {0.5, 0, 1}, {0.5, 0, 1}, {0.5, 0, 1}, {0.5, 0, 1}, // sensitivities
    {0.15, 0.05, 1},       // BlowMinTime, s
    {-14, -40, 0},         // BlowFull, dBFS
    {0.6, 0.2, 2},         // ClapGap, s
    {0.06, 0.03, 1},       // VoiceMinTime, s
    {0.06, 0, 1},          // VowelHold, s
    {0, 0, 1000},          // PitchCenter, Hz. 0: learnt from the player
    {7, 1, 24},            // PitchRange, semitones
    {0.5, 0, 1},           // Smoothing
    {0.2, 0, 0.3},         // SonarVolume, 0..1 of full scale. The highest is a safety limit
    {18400, 17000, 20000}, // SonarFrequency, Hz
    {12, 3, 50},           // SonarRange, cm
    {1, 0, 20},            // InputGain
};

// |FFT|^2 -> a band's power in units of samples squared (Hann window)
constexpr float kNorm = 2.0f / (static_cast<float>(kFft) * static_cast<float>(kFft) * 0.375f);

void bands(const float* p, std::array<float, kBands>& out)
{
    for (int b = 0; b < kBands; ++b)
    {
        const int lo = std::max(1, static_cast<int>(std::lround(kEdges[b] * kFft / kRate)));
        const int hi = std::max(lo + 1, static_cast<int>(std::lround(kEdges[b + 1] * kFft / kRate)));
        float sum = 0;
        for (int k = lo; k < hi; ++k)
            sum += p[k];
        out[at(b)] = sum;
    }
}

} // namespace

double optionDefault(int o) { return o >= 0 && o < kOptions ? kOption[o].standard : 0; }
double optionClamp(int o, double v) { return std::min(kOption[o].highest, std::max(kOption[o].lowest, v)); }
double sonarFrequency(double base, int tone) { return base + 800.0 * (tone < kTones ? tone : -1); }

// ------------------------------------------------------------------------------------------------ FFT

Fft::Fft(int n) : n_(n), rev_(at(n)), cos_(at(n / 2)), sin_(at(n / 2)), re_(at(n)), im_(at(n))
{
    int bits = 0;
    while ((1 << bits) < n)
        ++bits;
    for (int i = 0; i < n; ++i)
    {
        int r = 0;
        for (int b = 0; b < bits; ++b)
            if (i & (1 << b))
                r |= 1 << (bits - 1 - b);
        rev_[at(i)] = r;
    }
    for (int i = 0; i < n / 2; ++i)
    {
        cos_[at(i)] = static_cast<float>(std::cos(2 * kPi * i / n));
        sin_[at(i)] = static_cast<float>(-std::sin(2 * kPi * i / n));
    }
}

void Fft::power(const float* in, float* out)
{
    float *re = re_.data(), *im = im_.data();
    for (int i = 0; i < n_; ++i)
    {
        re[rev_[at(i)]] = in[i];
        im[i] = 0;
    }
    for (int len = 2; len <= n_; len <<= 1)
    {
        const int half = len / 2, step = n_ / len;
        for (int i = 0; i < n_; i += len)
            for (int k = 0; k < half; ++k)
            {
                const float c = cos_[at(k * step)], s = sin_[at(k * step)];
                const int a = i + k, b = a + half;
                const float tr = re[b] * c - im[b] * s, ti = re[b] * s + im[b] * c;
                re[b] = re[a] - tr;
                im[b] = im[a] - ti;
                re[a] += tr;
                im[a] += ti;
            }
    }
    for (int i = 0; i <= n_ / 2; ++i)
        out[i] = re[i] * re[i] + im[i] * im[i];
}

// ------------------------------------------------------------------------------------------------ start

Engine::Engine()
{
    for (int i = 0; i < kOptions; ++i)
        opt_[at(i)] = kOption[i].standard;
    on_ = {true, true, true, false};
    for (int i = 0; i < kFft; ++i)
        window_[at(i)] = static_cast<float>(0.5 - 0.5 * std::cos(2 * kPi * i / kFft));
    double sum = 0;
    for (int i = 0; i < 64; ++i) // 48 -> 12 kHz: passes to 4.6 kHz, stops from 6 kHz
    {
        const double t = i - 31.5, fc = 5300.0 / kRate, w = 2 * kPi * (i + 0.5) / 64;
        fir_[at(i)] = static_cast<float>(std::sin(2 * kPi * fc * t) / (kPi * t) * (0.42 - 0.5 * std::cos(w) + 0.08 * std::cos(2 * w)));
        sum += fir_[at(i)];
    }
    for (auto& v : fir_)
        v = static_cast<float>(v / sum);
    for (int i = 0; i < 240; ++i)
        sonWin_[at(i)] = static_cast<float>((0.5 - 0.5 * std::cos(2 * kPi * (i + 0.5) / 240)) / 120);
    for (int i = 0; i < 64; ++i)
    {
        sonShape_[at(i)] = static_cast<float>((0.5 - 0.5 * std::cos(2 * kPi * (i + 0.5) / 64)) / 32);
        sonCos_[at(i)] = static_cast<float>(std::cos(2 * kPi * i / 64));
        sonSin_[at(i)] = static_cast<float>(std::sin(2 * kPi * i / 64));
    }
    const double w = 2 * kPi * 900 / kRate, c = std::cos(w), alpha = std::sin(w) / std::sqrt(2.0), a0 = 1 + alpha;
    clapHigh_.b0 = clapHigh_.b2 = (1 + c) / 2 / a0;
    clapHigh_.b1 = -(1 + c) / a0;
    clapHigh_.a1 = -2 * c / a0;
    clapHigh_.a2 = (1 - alpha) / a0;
    for (int i = 0; i < 256; ++i)
        wave_[at(i)] = static_cast<float>(std::cos(2 * kPi * i / 256));
    reset();
}

void Engine::reset()
{
    s_ = State{};
    events_.clear();
    hops_ = ignoreUntil_ = 0;
    hist_.fill(0);
    refHist_.fill(0);
    p_.fill(0);
    smooth_.fill(0);
    band_.fill(0);
    slow_.fill(0);
    floor_.fill(0);
    snr_.fill(0);
    echo_.fill(0);
    gain_.fill(1);
    hpX_ = hpY_ = lhX_ = lhY_ = lhX2_ = lhY2_ = 0;
    settle_ = 0;
    for (auto& r : ref_)
        r.fill(0);
    for (auto& r : refLog_)
        r.fill(0);
    lagScore_.fill(0);
    micMean_.fill(-9);
    refMean_.fill(-9);
    micSum_.fill(0);
    refSum_.fill(0);
    lag_ = 4;
    refSeen_ = 0;
    firHist_.fill(0);
    low_.fill(0);
    clarity_ = f0_ = tonal_ = 0;
    voicedHops_ = unvoicedHops_ = jumpHops_ = 0;
    pitchSlow_ = pitchCenter_ = 0;
    voiceDb_ = -60;
    voiceFull_ = -18;
    vx_ = vy_ = rawX_ = rawY_ = rawSure_ = 0;
    vowelNext_ = -1;
    vowelHops_ = 0;
    blowDb_ = -60;
    blowPeak_ = 0;
    blowHops_ = quietHops_ = blowLatch_ = windHops_ = 0;
    clapHigh_.z1 = clapHigh_.z2 = 0;
    env_.fill(1e-10f);
    envPos_ = clapCool_ = 0;
    envBack_ = 1e-9f;
    onset_ = lastClap_ = -1;
    lastVoiced_ = -100000;
    voicedLevel_ = 0;
    row_.clear();
    task_ = kNone;
    sonarReset();
}

void Engine::say(int type, double value, double age, double duration)
{
    Event e;
    e.type = type;
    e.value = value;
    e.age = age;
    e.duration = duration;
    emit(e);
}

void Engine::enable(int d, bool on)
{
    if (on_[at(d)] == on)
        return;
    on_[at(d)] = on;
    if (d == kSonar)
        sonarReset();
    if (on)
        return;
    // Switched off in the middle: end what was going on, so that a game never has a start without an end
    if (d == kBlow)
    {
        if (s_.blowing)
            say(kBlowEnd, blowPeak_, 0, s_.blowTime);
        s_.blowing = false;
        s_.blow = s_.blowTime = s_.wind = blowPeak_ = 0;
        blowHops_ = 0;
    }
    else if (d == kClap)
    {
        row_.clear();
        onset_ = -1;
        s_.claps = 0;
    }
    else if (d == kVoice)
    {
        if (s_.voiced)
            say(kVoiceEnd, s_.pitch, 0, s_.voiceTime);
        s_.voiced = s_.steady = false;
        s_.pitch = s_.note = s_.loudness = s_.pitchAxis = s_.vowelX = s_.vowelY = s_.voiceTime = s_.vowelSure = 0;
        s_.vowels.fill(0);
        s_.vowel = -1;
        voicedHops_ = 0;
    }
}

void Engine::set(int o, double v)
{
    v = optionClamp(o, v);
    const bool changed = opt_[at(o)] != v;
    opt_[at(o)] = v;
    if (changed && o == kSonarFrequency)
        sonarReset();
}

void Engine::ignore(double seconds)
{
    const long long until = hops_ + static_cast<long long>(std::ceil(std::min(600.0, std::max(0.0, seconds)) * 100));
    ignoreUntil_ = seconds <= 0 ? 0 : std::max(ignoreUntil_, until);
}

float Engine::threshold(int d, float base) const { return base + static_cast<float>((0.5 - opt_[at(kSensitivityBlow + d)]) * 16); }
float Engine::under(std::size_t b) const { return std::max(floor_[b], cal_.room ? cal_.loud[b] * 0.35f : 0) + echo_[b]; }

// ------------------------------------------------------------------------------------------------ one step

void Engine::process(const float* hop, const float* reference)
{
    ++hops_;
    s_.time = static_cast<double>(hops_) / 100;
    std::array<float, kHop> x, raw;
    const float gain = static_cast<float>(opt_[kInputGain]);
    double sum = 0;
    float peak = 0;
    int hot = 0;
    for (std::size_t i = 0; i < kHop; ++i)
    {
        float v = hop[i];
        if (!(v > -8 && v < 8)) // also not a number
            v = 0;
        hot += std::fabs(v) > 0.985f;
        v *= gain;
        raw[i] = v;
        // without its constant part
        hpY_ = v - hpX_ + 0.9985 * hpY_;
        hpX_ = v;
        const float y = static_cast<float>(hpY_);
        x[i] = y;
        sum += static_cast<double>(y) * y;
        peak = std::max(peak, std::fabs(y));
    }
    if (std::fabs(hpY_) < 1e-20)
        hpY_ = 0;
    s_.level = db(static_cast<float>(sum / kHop));
    s_.peak = std::max(-120.0f, 20.0f * std::log10(peak + 1e-6f));
    s_.clipping = hot > 3;
    s_.ignoring = hops_ < ignoreUntil_;

    std::memmove(hist_.data(), hist_.data() + kHop, (kFft - kHop) * sizeof(float));
    std::memcpy(hist_.data() + (kFft - kHop), x.data(), kHop * sizeof(float));
    // 12 kHz
    std::memmove(low_.data(), low_.data() + kHop / 4, (kLow - kHop / 4) * sizeof(float));
    for (int i = 0; i < kHop; i += 4)
    {
        std::memmove(firHist_.data(), firHist_.data() + 4, 60 * sizeof(float));
        std::memcpy(firHist_.data() + 60, x.data() + i, 4 * sizeof(float));
        float v = 0;
        for (std::size_t k = 0; k < 64; ++k)
            v += firHist_[k] * fir_[k];
        // a high-pass at 75 Hz, twice: rumble has no pitch
        lhY_ = 0.9615 * (lhY_ + v - lhX_);
        lhX_ = v;
        lhY2_ = 0.9615 * (lhY2_ + lhY_ - lhX2_);
        lhX2_ = lhY_;
        low_[at(kLow - kHop / 4 + i / 4)] = static_cast<float>(lhY2_);
    }
    if (std::fabs(lhY_) < 1e-20)
        lhY_ = lhY2_ = 0;

    spectrum();
    echo(reference);
    follow();
    pitch();
    if (clarity_ > 0.8f && s_.settled && snr_[5] + snr_[9] > 16)
    {
        lastVoiced_ = hops_;
        float level = 0;
        for (std::size_t b = 6; b <= 12; ++b)
            level += slow_[b];
        voicedLevel_ = std::max(voicedLevel_ * 0.97f, level);
    }
    const bool ready = s_.settled && task_ != kRoom;
    if (on_[kClap])
        clap(x.data());
    if (ready && on_[kBlow])
        blow();
    if (ready && on_[kVoice])
        voice();
    if (on_[kSonar])
        sonar(raw.data());
    task();
}

void Engine::spectrum()
{
    for (std::size_t i = 0; i < kFft; ++i)
        tmp_[i] = hist_[i] * window_[i];
    fft_.power(tmp_.data(), p_.data());
    for (std::size_t i = 0; i < p_.size(); ++i)
    {
        p_[i] *= kNorm;
        smooth_[i] += (p_[i] - smooth_[i]) * 0.16f;
    }
    bands(p_.data(), band_);
    for (std::size_t b = 0; b < kBands; ++b)
        slow_[b] += (band_[b] - slow_[b]) * 0.2f;
    // How uneven the spectrum is from 280 to 6000 Hz, in dB: about 2 to 3 for noise, 5 and more for tones
    constexpr int lo = 6, hi = 128, reach = 5;
    double sum = 0, sum2 = 0;
    float around = 0;
    for (int k = lo - reach; k <= lo + reach; ++k)
        around += smooth_[at(k)];
    for (int k = lo; k < hi; ++k)
    {
        const double d = db(smooth_[at(k)] * (2 * reach + 1) / (around + kTiny));
        sum += d;
        sum2 += d * d;
        around += smooth_[at(k + reach + 1)] - smooth_[at(k - reach)];
    }
    constexpr double n = hi - lo;
    tonal_ = static_cast<float>(std::sqrt(std::max(0.0, sum2 / n - sum / n * sum / n)));
}

// What the speakers play, as the microphone will hear it: a gain for each band, one delay for all. Both are learnt while it plays
void Engine::echo(const float* reference)
{
    s_.reference = reference != nullptr;
    refSeen_ = reference ? 100 : std::max(0, refSeen_ - 1);
    if (refSeen_ == 0)
    {
        echo_.fill(0);
        s_.echo = -120;
        return;
    }
    for (std::size_t i = kRefHops - 1; i > 0; --i)
    {
        ref_[i] = ref_[i - 1];
        refLog_[i] = refLog_[i - 1];
    }
    std::memmove(refHist_.data(), refHist_.data() + kHop, (kFft - kHop) * sizeof(float));
    if (reference)
        std::memcpy(refHist_.data() + (kFft - kHop), reference, kHop * sizeof(float));
    else
        std::memset(refHist_.data() + (kFft - kHop), 0, kHop * sizeof(float));
    for (std::size_t i = 0; i < kFft; ++i)
        tmp_[i] = refHist_[i] * window_[i];
    fft_.power(tmp_.data(), refP_.data());
    for (float& v : refP_)
        v *= kNorm;
    bands(refP_.data(), ref_[0]);
    std::array<float, kBands> mic;
    for (std::size_t b = 0; b < kBands; ++b)
    {
        const float r = std::log10(ref_[0][b] + 1e-9f), m = std::log10(band_[b] + 1e-9f);
        refMean_[b] += (r - refMean_[b]) * 0.01f;
        micMean_[b] += (m - micMean_[b]) * 0.01f;
        refLog_[0][b] = r - refMean_[b];
        mic[b] = m - micMean_[b];
    }
    // The delay that fits best: the changes of both, band by band, compared at each delay
    int best = lag_;
    for (int l = 0; l < kLags; ++l)
    {
        float c = 0;
        for (std::size_t b = 3; b < kBands; ++b)
            c += mic[b] * refLog_[at(l)][b];
        lagScore_[at(l)] += (c - lagScore_[at(l)]) * 0.01f;
        if (lagScore_[at(l)] > lagScore_[at(best)] * 1.02f)
            best = l;
    }
    if (lagScore_[at(best)] > 0)
        lag_ = best;
    float all = 0;
    for (std::size_t b = 0; b < kBands; ++b)
    {
        float near = 0;
        for (int l = std::max(0, lag_ - 3); l <= lag_ + 2; ++l)
            near = std::max(near, ref_[at(l)][b]);
        float tail = 0, fade = 0.5f; // the room goes on sounding: 3 dB less every 10 ms
        for (int l = lag_ + 3; l < std::min(kRefHops, lag_ + 24); ++l, fade *= 0.5f)
            tail = std::max(tail, ref_[at(l)][b] * fade);
        // compared over half a second, so that the room's own ringing counts too
        micSum_[b] += (std::max(0.0f, band_[b] - floor_[b]) - micSum_[b]) * 0.03f;
        refSum_[b] += (ref_[at(lag_)][b] - refSum_[b]) * 0.03f;
        if (refSum_[b] > 1e-8f)
        {
            const float q = micSum_[b] / refSum_[b];
            if (q < gain_[b])
                gain_[b] += (q - gain_[b]) * 0.05f;
            else
                gain_[b] = std::min(gain_[b] * 1.02f + 1e-9f, q);
        }
        const float heard = std::max(near, tail) * gain_[b];
        echo_[b] = heard * 3;
        all += heard;
    }
    s_.echo = std::max(-120.0f, db(all));
}

// The room's own noise: follows down quickly and up slowly
void Engine::follow()
{
    constexpr int kSettle = 35; // 0.35 s at the start to hear the room
    const bool busy = s_.blowing || s_.voiced || onset_ >= 0;
    float n = 0;
    for (std::size_t b = 0; b < kBands; ++b)
    {
        if (settle_ < kSettle)
        {
            if (settle_ >= 3)
                floor_[b] += (band_[b] - floor_[b]) / static_cast<float>(settle_ - 2);
        }
        else if (slow_[b] < floor_[b])
            floor_[b] += (slow_[b] - floor_[b]) * 0.06f;
        else
            floor_[b] *= busy ? 1.0012f : 1.0045f; // 0.5 and 2 dB a second
        floor_[b] = std::max(floor_[b], 1e-10f);
        snr_[b] = db(band_[b]) - db(under(b));
        n += floor_[b];
    }
    if (settle_ < kSettle)
        ++settle_;
    s_.settled = settle_ >= kSettle;
    s_.noise = std::max(-120.0f, db(n));
}

// ------------------------------------------------------------------------------------------------ blow

void Engine::blow()
{
    // Breath on a microphone: rumble and hiss at once, no pitch, no tones, for longer than a "p" or an "f". Wind has the rumble
    // without the hiss; "s" and "sh" the hiss without the rumble; voices and music have tones
    const auto mean = [&](std::size_t lo, std::size_t hi) {
        float v = 0;
        for (std::size_t b = lo; b <= hi; ++b)
            v += snr_[b];
        return v / static_cast<float>(hi - lo + 1);
    };
    const auto power = [&](std::size_t lo, std::size_t hi) {
        float v = 0;
        for (std::size_t b = lo; b <= hi; ++b)
            v += band_[b];
        return v;
    };
    const float low = mean(1, 6), mid = mean(7, 13), high = mean(14, 19);
    const float pLow = power(1, 6), pRest = power(7, 19);
    const float t = threshold(kBlow, 13);
    const float slope = db(pLow) - db(pRest); // rumble over the rest
    const bool hold = s_.blowing;
    const float k = hold ? 5.0f : 0.0f;
    const bool loud = low > t - k && mid > t - 3 - k && high > t - 6 - k;
    const float dull = db(pLow) - db(power(14, 19)); // rumble over hiss: some 5 to 25 dB in a breath, 30 and more in wind
    const bool shape = slope > (hold ? -10.0f : -7.0f) && slope < (hold ? 24.0f : 20.0f) && dull < (hold ? 33.0f : 28.0f) + static_cast<float>((opt_[kSensitivityBlow] - 0.5) * 12);
    const bool noisy = hold ? tonal_ < 6 && clarity_ < 0.85f : tonal_ < 4.6f && clarity_ < 0.72f;
    const bool is = loud && shape && noisy;
    const bool windy = low > t && !is && (slope > 18 || dull > 28);
    windHops_ = windy && !hold ? std::min(60, windHops_ + 2) : std::max(0, windHops_ - 1); // for half a second after a gust
    s_.wind += ((windy ? clamp01((low - t) / 25) : 0) - s_.wind) * 0.1f;
    blowHops_ = is ? blowHops_ + 1 : std::max(0, blowHops_ - 2);
    quietHops_ = is ? 0 : quietHops_ + 1;

    // Strength: the level between "just a blow" and "full", in dB
    const float level = db(pLow + pRest);
    float base = 0;
    for (std::size_t b = 1; b <= 19; ++b)
        base += under(b);
    const float full = cal_.blow ? cal_.blowFull : static_cast<float>(opt_[kBlowFull]);
    const float start = std::min(db(base) + 10, full - 12);
    const float want = is || (hold && quietHops_ < 4) ? clamp01((level - start) / (full - start)) : 0;
    const float ease = static_cast<float>(0.5 - 0.42 * opt_[kSmoothing]);
    blowDb_ += (level - blowDb_) * 0.3f;
    // a drum, a cymbal or a slammed door only fades; a breath goes on
    std::memmove(blowHiss_.data(), blowHiss_.data() + 1, 11 * sizeof(float));
    blowHiss_[11] = high;
    float tilt = 0;
    for (std::size_t i = 0; i < 12; ++i)
        tilt += blowHiss_[i] * (static_cast<float>(i) - 5.5f) / 143;
    blowTop_ = blowHops_ == 0 ? high : std::max(blowTop_, high);
    const bool fades = tilt < -0.7f || (blowHiss_[11] + blowHiss_[10] + blowHiss_[9]) / 3 < blowTop_ - 12;

    if (!hold)
    {
        s_.blow = s_.blowTime = blowPeak_ = 0;
        const int need = std::max(3, static_cast<int>(std::lround(opt_[kBlowMinTime] * 100)));
        if (blowLatch_ > 0) // it went on too long and was taken for a fan: only silence ends that
            blowLatch_ = is ? 30 : blowLatch_ - 1;
        else if (blowHops_ >= need && !s_.ignoring && hops_ - lastVoiced_ > 25 && !fades && windHops_ < 12)
        {
            s_.blowing = true;
            blowStart_ = s_.time - blowHops_ * 0.01;
            s_.blow = blowPeak_ = want * 0.6f;
            lastBlow = {low, mid, high, slope, dull, tonal_, clarity_, level};
            say(kBlowStart, want, blowHops_ * 0.01);
        }
        return;
    }
    s_.blow += (want - s_.blow) * ease;
    s_.blowTime = static_cast<float>(s_.time - blowStart_);
    blowPeak_ = std::max(blowPeak_, s_.blow);
    const bool endless = s_.blowTime > 12; // nobody has that much breath
    if (quietHops_ < 9 && !endless)
        return;
    s_.blowing = false;
    say(kBlowEnd, blowPeak_, quietHops_ * 0.01, s_.blowTime - quietHops_ * 0.01);
    s_.blow = s_.blowTime = 0;
    blowHops_ = 0;
    if (endless)
    {
        blowLatch_ = 30;
        for (std::size_t b = 0; b < kBands; ++b)
            floor_[b] = std::max(floor_[b], slow_[b]);
    }
}

// ------------------------------------------------------------------------------------------------ calibration

bool Engine::calibrate(Task t, int vowel, double seconds)
{
    if (task_ != kNone)
        return false;
    task_ = t;
    taskVowel_ = vowel;
    taskHops_ = 0;
    taskLeft_ = std::max(20, static_cast<int>(std::lround(std::min(30.0, seconds) * 100)));
    taskBands_.clear();
    taskA_.clear();
    taskB_.clear();
    return true;
}

void Engine::task()
{
    if (task_ == kNone)
        return;
    ++taskHops_;
    if (task_ == kRoom)
        taskBands_.push_back(band_);
    else if (task_ == kVowelTask && s_.voiced && s_.voiceTime > 0.15f)
    {
        taskA_.push_back(rawX_);
        taskB_.push_back(rawY_);
    }
    else if (task_ == kBlowTask && s_.blowing && s_.blowTime > 0.1f)
        taskA_.push_back(blowDb_);
    // a vowel or a blow may begin late: up to 5 seconds more
    const bool enough = task_ == kRoom || static_cast<int>(taskA_.size()) >= std::min(taskLeft_, 60);
    if (taskHops_ < taskLeft_ || (!enough && taskHops_ < taskLeft_ + 500))
        return;
    const auto part = [](std::vector<float> v, double q) {
        std::sort(v.begin(), v.end());
        return v[static_cast<std::size_t>(q * static_cast<double>(v.size() - 1))];
    };
    Event e;
    e.type = kCalibrated;
    e.count = task_;
    e.vowel = task_ == kVowelTask ? taskVowel_ : -1;
    if (task_ == kRoom)
    {
        float total = 0;
        for (std::size_t b = 0; b < kBands; ++b)
        {
            std::vector<float> v;
            for (const auto& f : taskBands_)
                v.push_back(f[b]);
            cal_.loud[b] = part(v, 0.98);
            floor_[b] = std::max(1e-10f, part(v, 0.4));
            total += part(v, 0.6);
        }
        cal_.room = true;
        settle_ = 1000;
        s_.settled = true;
        e.value = 1;
        e.duration = std::max(-120.0f, db(total)); // how loud the room is
        if (db(total) > -30)
            e.name = "the room is loud: the player has to be louder";
    }
    else if (!enough)
        e.name = task_ == kBlowTask ? "nobody blew" : "no voice was heard";
    else if (task_ == kBlowTask)
    {
        cal_.blow = true;
        cal_.blowFull = std::min(0.0f, std::max(-50.0f, part(taskA_, 0.8)));
        e.value = 1;
        e.duration = cal_.blowFull;
    }
    else
    {
        const float spreadX = part(taskA_, 0.85) - part(taskA_, 0.15), spreadY = part(taskB_, 0.85) - part(taskB_, 0.15);
        if (spreadX > 0.9f || spreadY > 0.6f)
            e.name = "the vowel was not held";
        else
        {
            const std::size_t v = at(taskVowel_);
            cal_.vowelSet[v] = true;
            cal_.vowelX[v] = part(taskA_, 0.5);
            cal_.vowelY[v] = part(taskB_, 0.5);
            e.value = 1;
        }
    }
    task_ = kNone;
    taskBands_.clear();
    emit(e);
}

} // namespace breath
