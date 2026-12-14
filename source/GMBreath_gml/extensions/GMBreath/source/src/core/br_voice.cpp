// The voice: pitch, loudness and which vowel it is
#include "br_engine.h"
#include "br_math.h"

#include <algorithm>
#include <cmath>
#include <complex>

namespace breath
{
namespace
{

// The places on the axes: x from back (-1: o, u) to front (1: e, i), y from closed (0: i, u) to open (1: a)
constexpr float kPlaceX[kVowels] = {0, 1, 1, -1, -1}; // a e i o u
constexpr float kPlaceY[kVowels] = {1, 0.47f, 0, 0.5f, 0};

// The first two resonances (formants) of these vowels in a man's mouth, in Hz: rounded averages of what studies of English, Spanish,
// Italian and Japanese speakers give. A woman's are about 17% higher, a child's 35%
constexpr float kFirst[kVowels] = {730, 470, 290, 480, 310};
constexpr float kSecond[kVowels] = {1300, 1900, 2280, 900, 850};
inline float placeX(float second) { return std::log(second / 1300) / std::log(2300.0f / 1300); }
inline float placeY(float first) { return std::log(first / 300) / std::log(800.0f / 300); }

constexpr int kOrder = 13;

// All zeros of x^n + a1 x^(n-1) + ... + an (Aberth's method)
void roots(const double* a, std::array<std::complex<double>, kOrder>& z)
{
    for (int i = 0; i < kOrder; ++i)
        z[at(i)] = std::polar(0.9, 2 * kPi * (i + 0.3) / kOrder);
    for (int turn = 0; turn < 40; ++turn)
    {
        double most = 0;
        for (std::size_t i = 0; i < kOrder; ++i)
        {
            std::complex<double> p = 1, d = 0, sum = 0;
            for (int k = 1; k <= kOrder; ++k)
            {
                d = d * z[i] + p;
                p = p * z[i] + a[k];
            }
            for (std::size_t j = 0; j < kOrder; ++j)
                if (j != i)
                    sum += 1.0 / (z[i] - z[j] + 1e-12);
            const std::complex<double> w = p / (d + 1e-30), move = w / (1.0 - w * sum);
            z[i] -= move;
            most = std::max(most, std::abs(move));
        }
        if (most < 1e-6)
            break;
    }
}

} // namespace

// The pitch from the 12 kHz side, with McLeod's method ("A smarter way to find pitch", 2005)
void Engine::pitch()
{
    constexpr int kWindow = 420, kMin = 13, kMax = 172; // 70 to 920 Hz
    const float* x = low_.data() + kLow - kWindow - kMax;
    std::array<float, kMax + 1> n;
    double m = 0;
    for (int i = 0; i < kWindow; ++i)
        m += 2.0 * x[i] * x[i];
    const double power = m / 2 / kWindow;
    n[0] = 1;
    for (int lag = 1; lag <= kMax; ++lag)
    {
        const float* y = x + lag;
        float r = 0;
        for (int i = 0; i < kWindow; ++i)
            r += x[i] * y[i];
        m += static_cast<double>(y[kWindow - 1]) * y[kWindow - 1] - static_cast<double>(y[-1]) * y[-1];
        n[at(lag)] = m > 1e-12 ? static_cast<float>(2 * r / m) : 0;
    }
    clarity_ = f0_ = 0;
    if (power < 1e-9)
        return;
    // The top of every hump above zero; the first that comes close to the best is the pitch
    std::array<int, 64> tops;
    int count = 0, i = 1;
    float best = 0;
    while (i < kMax && n[at(i)] > 0)
        ++i;
    while (i < kMax)
    {
        while (i < kMax && n[at(i)] <= 0)
            ++i;
        int top = i;
        for (; i < kMax && n[at(i)] > 0; ++i)
            if (n[at(i)] > n[at(top)])
                top = i;
        if (top >= kMin && top < kMax - 1 && count < 64)
        {
            tops[at(count++)] = top;
            best = std::max(best, n[at(top)]);
        }
    }
    for (int k = 0; k < count; ++k)
    {
        const int t = tops[at(k)];
        if (n[at(t)] < best * 0.94f)
            continue;
        const float a = n[at(t - 1)], b = n[at(t)], c = n[at(t + 1)], d = a - 2 * b + c;
        const float shift = std::fabs(d) > 1e-9f ? std::min(0.5f, std::max(-0.5f, 0.5f * (a - c) / d)) : 0;
        clarity_ = std::min(1.0f, b - 0.25f * (a - c) * shift);
        f0_ = 12000.0f / (static_cast<float>(t) + shift);
        break;
    }
}

void Engine::voice()
{
    const float t = threshold(kVoice, 11);
    int over = 0;
    float level = 0, best = 0;
    for (std::size_t b = 1; b <= 16; ++b)
    {
        over += snr_[b] > t;
        best = std::max(best, snr_[b]);
        level += band_[b];
    }
    const bool hold = s_.voiced;
    const bool is = clarity_ > (hold ? 0.62f : 0.8f) && (hold ? best > t - 4 : over >= 3) && f0_ >= 70 && f0_ <= 920;
    const float ease = static_cast<float>(0.55 - 0.45 * opt_[kSmoothing]);
    if (is)
    {
        ++voicedHops_;
        unvoicedHops_ = 0;
        if (pitchSlow_ <= 0 || voicedHops_ <= 2)
            pitchSlow_ = f0_;
        // a jump of a quarter of an octave has to last 50 ms: before, it is a mistake, not a song
        if (std::fabs(std::log2(f0_ / pitchSlow_)) < 0.25f)
        {
            pitchSlow_ *= std::pow(f0_ / pitchSlow_, ease);
            jumpHops_ = 0;
        }
        else if (++jumpHops_ > 4)
        {
            pitchSlow_ = f0_;
            jumpHops_ = 0;
        }
        voiceDb_ = voicedHops_ == 1 ? db(level) : voiceDb_ + (db(level) - voiceDb_) * ease;
    }
    else
    {
        ++unvoicedHops_;
        if (!hold)
            voicedHops_ = std::max(0, voicedHops_ - 3);
    }
    if (!hold && is && voicedHops_ >= std::max(3, static_cast<int>(std::lround(opt_[kVoiceMinTime] * 100))) && !s_.ignoring && !s_.blowing)
    {
        s_.voiced = true;
        s_.voiceTime = static_cast<float>(voicedHops_) * 0.01f;
        if (pitchCenter_ <= 0)
            pitchCenter_ = pitchSlow_;
        vowelNext_ = s_.vowel = -1;
        vowelHops_ = 0;
        measureVowel();
        vx_ = rawX_;
        vy_ = rawY_;
        say(kVoiceStart, pitchSlow_, s_.voiceTime);
    }
    else if (hold && unvoicedHops_ >= 9)
    {
        s_.voiced = s_.steady = false;
        say(kVoiceEnd, s_.pitch, 0.09, s_.voiceTime - 0.09);
        s_.pitch = s_.note = s_.vowelSure = s_.voiceTime = 0;
        s_.vowel = -1;
        voicedHops_ = 0;
        pitchSlow_ = 0;
    }
    if (!s_.voiced)
    {
        // the axes go back to the middle
        for (float* v : {&s_.loudness, &s_.pitchAxis, &s_.vowelX, &s_.vowelY})
            *v = std::fabs(*v) < 0.001f ? 0 : *v * (1 - ease);
        for (float& v : s_.vowels)
            v = v < 0.001f ? 0 : v * (1 - ease);
        return;
    }
    if (hold)
        s_.voiceTime += 0.01f;
    s_.pitch = pitchSlow_;
    s_.note = 69 + 12 * std::log2(pitchSlow_ / 440);
    if (is)
        pitchCenter_ *= std::pow(pitchSlow_ / pitchCenter_, 0.002f); // the player's own middle, over several seconds of voice
    const float center = opt_[kPitchCenter] > 0 ? static_cast<float>(opt_[kPitchCenter]) : pitchCenter_;
    const float axis = std::min(1.0f, std::max(-1.0f, 12 * std::log2(pitchSlow_ / center) / static_cast<float>(opt_[kPitchRange])));
    s_.pitchAxis += (axis - s_.pitchAxis) * ease;
    // Loudness from just heard to the loudest of this player
    voiceFull_ = std::max(voiceFull_ - 0.002f, std::max(-30.0f, voiceDb_));
    const float start = std::min(std::max(s_.noise + 12, -62.0f), voiceFull_ - 15);
    s_.loudness += (clamp01((voiceDb_ - start) / (voiceFull_ - start)) - s_.loudness) * ease;
    if (is)
        vowel();
}

// Where the mouth is: the harmonics of the voice show how it colours the sound. Their tops, joined, are an envelope without the
// pitch in it; linear prediction finds the resonances in that, and the first two tell the vowel
void Engine::measureVowel()
{
    constexpr int kLen = 512, kGrid = 128;
    tmp_.fill(0);
    for (int i = 0; i < kLen; ++i)
        tmp_[at(i)] = low_[at(kLow - kLen + i)] * window_[at(i * 2 + 1)];
    std::array<float, kFft / 2 + 1> p;
    fft_.power(tmp_.data(), p.data());
    constexpr float hzPerBin = 12000.0f / kFft, hzPerCell = 6000.0f / kGrid;
    const float f0 = f0_ > 0 ? f0_ : pitchSlow_;
    const int n = std::min(80, static_cast<int>(5200 / f0));
    if (n < 4)
        return;
    std::array<float, 81> h;
    float top = -200;
    for (int k = 1; k <= n; ++k)
    {
        const float hz = f0 * static_cast<float>(k);
        const int lo = std::max(1, static_cast<int>((hz - f0 * 0.25f) / hzPerBin)), hi = std::min(kFft / 2, static_cast<int>(std::ceil((hz + f0 * 0.25f) / hzPerBin)));
        float v = 0;
        for (int i = lo; i <= hi; ++i)
            v = std::max(v, p[at(i)]);
        // gives back what the two high-passes took, and lifts the highs: a voice falls by some 8 dB an octave
        h[at(k)] = db(v * 1e3f) + 20 * std::log10(1 + (75.0f / hz) * (75.0f / hz)) + 28 * std::log10(hz / 1000);
        top = std::max(top, h[at(k)]);
    }
    std::array<double, kOrder + 1> r{};
    for (int i = 0; i <= kGrid; ++i)
    {
        const float u = static_cast<float>(i) * hzPerCell / f0;
        const int k = std::min(n, std::max(1, static_cast<int>(u)));
        const float part = std::min(1.0f, std::max(0.0f, u - static_cast<float>(k))), v = h[at(k)] + (h[at(std::min(n, k + 1))] - h[at(k)]) * part;
        const double power = std::pow(10.0, static_cast<double>(v - top) / 10) * (i == 0 || i == kGrid ? 0.5 : 1);
        for (std::size_t o = 0; o <= kOrder; ++o)
            r[o] += power * static_cast<double>(wave_[at(static_cast<long long>(o) * i % (2 * kGrid))]);
    }
    for (int o = 0; o <= kOrder; ++o)
    {
        const double w = 2 * kPi * 40 / 12000 * o;
        r[at(o)] *= std::exp(-0.5 * w * w);
    }
    r[0] *= 1 + 1e-5;
    // Levinson and Durbin
    std::array<double, kOrder + 1> a{}, was{};
    a[0] = 1;
    double rest = r[0];
    for (std::size_t i = 1; i <= kOrder; ++i)
    {
        double s = r[i];
        for (std::size_t j = 1; j < i; ++j)
            s += a[j] * r[i - j];
        const double k = -s / rest;
        was = a;
        for (std::size_t j = 1; j < i; ++j)
            a[j] = was[j] + k * was[i - j];
        a[i] = k;
        rest *= 1 - k * k;
        if (!(rest > 0))
            return;
    }
    std::array<std::complex<double>, kOrder> z;
    roots(a.data(), z);
    std::array<float, kOrder> f;
    std::size_t count = 0;
    for (const auto& q : z)
    {
        const double hz = std::arg(q) * 6000 / kPi, wide = -std::log(std::abs(q) + 1e-12) * 12000 / kPi;
        if (q.imag() > 1e-3 && hz > 180 && hz < 4500 && wide < 700)
            f[count++] = static_cast<float>(hz);
    }
    if (count < 2)
        return;
    std::sort(f.begin(), f.begin() + static_cast<std::ptrdiff_t>(count));
    // high voices have shorter mouths
    const float size = std::min(1.42f, std::max(1.0f, 1 + 0.36f * std::log2(std::max(70.0f, f0) / 115)));
    std::size_t first = 0;
    if (count > 2 && f[0] < 250 * size && f[1] < 520 * size) // the voice itself, not the mouth
        first = 1;
    rawX_ = std::min(1.6f, std::max(-1.4f, placeX(f[first + 1] / size)));
    rawY_ = std::min(1.4f, std::max(-0.5f, placeY(f[first] / size)));
    rawSure_ = clamp01((clarity_ - 0.55f) / 0.35f);
}

void Engine::vowel()
{
    if (hops_ % 2 == 0) // 50 times a second is enough
        measureVowel();
    const float ease = static_cast<float>(0.5 - 0.42 * opt_[kSmoothing]);
    vx_ += (rawX_ - vx_) * ease;
    vy_ += (rawY_ - vy_) * ease;
    // Which vowel: the nearest place, the player's own where they showed it. The axes: the same places, pulled to the corners
    std::array<float, kVowels> near{};
    float sum = 0, pull = 0, px = 0, py = 0;
    std::size_t best = 0;
    for (std::size_t v = 0; v < kVowels; ++v)
    {
        const float cx = cal_.vowelSet[v] ? cal_.vowelX[v] : placeX(kSecond[v]), cy = cal_.vowelSet[v] ? cal_.vowelY[v] : placeY(kFirst[v]);
        const float dx = vx_ - cx, dy = (vy_ - cy) * 0.9f, far = dx * dx + dy * dy;
        near[v] = std::exp(-far / 0.1f) + 1e-6f;
        sum += near[v];
        if (near[v] > near[best])
            best = v;
        const float g = std::exp(-far / 0.12f);
        pull += g;
        px += g * (kPlaceX[v] - cx);
        py += g * (kPlaceY[v] - cy);
    }
    for (std::size_t v = 0; v < kVowels; ++v)
        s_.vowels[v] = near[v] / sum;
    const float x = vx_ + px / std::max(0.4f, pull), y = vy_ + py / std::max(0.4f, pull);
    s_.vowelX = std::min(1.0f, std::max(-1.0f, x * 1.05f));
    s_.vowelY = std::min(1.0f, std::max(-1.0f, (y - 0.5f) * 2.1f));
    s_.vowelSure = s_.vowels[best] * rawSure_;
    const int now = static_cast<int>(best);
    vowelHops_ = now == vowelNext_ ? vowelHops_ + 1 : 0;
    vowelNext_ = now;
    s_.steady = vowelHops_ >= 15;
    if (now != s_.vowel && vowelHops_ >= static_cast<int>(std::lround(opt_[kVowelHold] * 100)) && s_.vowels[best] > 0.6f && rawSure_ > 0.15f)
    {
        s_.vowel = now;
        Event e;
        e.type = kVowel;
        e.vowel = now;
        e.value = s_.vowelSure;
        e.age = vowelHops_ * 0.01;
        emit(e);
    }
}

} // namespace breath
