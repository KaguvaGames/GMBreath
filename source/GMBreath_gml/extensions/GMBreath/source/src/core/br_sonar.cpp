// Sonar: the speaker plays three quiet tones above what most people hear. What comes back from a hand that comes near is a little higher,
// from one that goes away a little lower (Doppler). Each tone is turned down to 0 Hz, 800 times a second: what stands still stays
// still there, whatever the room looks like, and what moves turns around. Works without knowing the loudness of speaker and microphone.
#include "br_engine.h"
#include "br_math.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace breath
{

void Engine::sonarReset()
{
    for (int i = 0; i <= kTones; ++i)
    {
        tones_[at(i)] = Tone{};
        tones_[at(i)].f = sonarFrequency(opt_[kSonarFrequency], i);
    }
    sonHist_.fill(0);
    sonN_ = 0;
    sonBin_.fill(0);
    sonFloor_.fill(0);
    sonNoise_ = sonOff_ = sonTone_ = sonSpeed_ = sonQuiet_ = sonPush_ = 0;
    sonTime_ = 0;
    sonRun_ = sonCool_ = sonGone_ = 0;
    sonFired_ = false;
    s_.sonar = on_[kSonar] ? 1 : 0;
    s_.handMoving = false;
    s_.handSpeed = s_.handTravel = s_.handPosition = s_.sonarSignal = 0;
}

void Engine::sonar(const float* x)
{
    constexpr int kStep = 60, kParts = kHop / kStep; // 800 a second
    for (int part = 0; part < kParts; ++part)
    {
        std::memmove(sonHist_.data(), sonHist_.data() + kStep, (240 - kStep) * sizeof(float));
        std::memcpy(sonHist_.data() + 240 - kStep, x + part * kStep, kStep * sizeof(float));
        for (Tone& t : tones_)
        {
            const double step = 2 * kPi * t.f / kRate;
            t.phase = std::fmod(t.phase + step * kStep, 2 * kPi); // at the window's first sample
            double cr = std::cos(t.phase), ci = -std::sin(t.phase), re = 0, im = 0;
            const double br = std::cos(step), bi = -std::sin(step);
            for (std::size_t i = 0; i < 240; ++i)
            {
                const double v = static_cast<double>(sonHist_[i]) * static_cast<double>(sonWin_[i]), r = cr * br - ci * bi;
                re += v * cr;
                im += v * ci;
                ci = cr * bi + ci * br;
                cr = r;
            }
            t.re[at(sonN_ % 64)] = static_cast<float>(re);
            t.im[at(sonN_ % 64)] = static_cast<float>(im);
        }
        ++sonN_;
    }
    if (sonN_ < 72)
        return;
    sonTime_ += 0.01;

    // The last 80 ms of each tone as a spectrum, 12.5 Hz (11 cm a second) a bin: what comes nearer is right of the middle, what goes
    // away left of it. The quiet place beside the tones tells what is only noise
    std::array<float, kSonBins> up{}, down{};
    float off = 0, tone = 0, steady = 0;
    for (int k = 0; k <= kTones; ++k)
    {
        Tone& t = tones_[at(k)];
        // microphone and speaker may have different clocks: the still part turns slowly. Turn it back
        const std::size_t now = at((sonN_ + 63) % 64), was = at((sonN_ + 55) % 64);
        const float turnR = t.re[now] * t.re[was] + t.im[now] * t.im[was], turnI = t.im[now] * t.re[was] - t.re[now] * t.im[was];
        t.turnR += (turnR - t.turnR) * 0.01f;
        t.turnI += (turnI - t.turnI) * 0.01f;
        double slip = k < kTones && t.turnR > 0 ? std::atan2(t.turnI, t.turnR) / 8 : 0;
        if (std::fabs(slip) > 0.03)
            slip = 0;
        std::array<float, 64> re, im;
        for (std::size_t i = 0; i < 64; ++i)
        {
            const std::size_t j = (at(sonN_) + i) % 64;
            const float c = static_cast<float>(std::cos(slip * static_cast<double>(i))), s = static_cast<float>(-std::sin(slip * static_cast<double>(i)));
            const float w = static_cast<float>(sonShape_[i]);
            re[i] = (t.re[j] * c - t.im[j] * s) * w;
            im[i] = (t.re[j] * s + t.im[j] * c) * w;
        }
        if (k < kTones)
        {
            tone += t.re[now] * t.re[now] + t.im[now] * t.im[now];
            const float length = std::sqrt(turnR * turnR + turnI * turnI), one = length > 1e-13f ? 0.01f / length : 0;
            t.wayR += turnR * one - t.wayR * 0.01f;
            t.wayI += turnI * one - t.wayI * 0.01f;
            steady += std::sqrt(t.wayR * t.wayR + t.wayI * t.wayI) / kTones;
        }
        for (std::size_t b = 0; b < kSonBins; ++b)
        {
            float a = 0, c = 0, d = 0, f = 0; // even and odd parts: both sides at once
            for (std::size_t i = 0; i < 64; ++i)
            {
                const std::size_t q = (b + kSonFirst) * i % 64;
                a += re[i] * sonCos_[q];
                c += im[i] * sonSin_[q];
                d += im[i] * sonCos_[q];
                f += re[i] * sonSin_[q];
            }
            const float plus = (a + c) * (a + c) + (d - f) * (d - f), minus = (a - c) * (a - c) + (d + f) * (d + f);
            if (k < kTones)
            {
                up[b] += plus / kTones;
                down[b] += minus / kTones;
            }
            else
                off += (plus + minus) / (2 * kSonBins);
        }
    }
    sonTone_ += (tone / kTones - sonTone_) * 0.02f;
    sonOff_ += (off - sonOff_) * 0.4f;
    sonNoise_ += (off - sonNoise_) * (off < sonNoise_ ? 0.1f : 0.02f);

    // Is the tone there at all? 1.2 s to find out, then always
    const float signal = db(sonTone_ * 1e6f) - db(sonNoise_ * 1e6f);
    s_.sonarSignal = signal;
    // A tone goes on turning as it did, whatever its loudness; noise doesn't, also when a silence makes the ratio above look good
    const bool heard = signal > 26 && sonTone_ > 1e-11f && steady > 0.5f;
    const auto lost = [&](const char* why) {
        s_.sonar = 3;
        Event q;
        q.type = kSonarUnavailable;
        q.value = signal;
        q.name = why;
        emit(q);
    };
    if (sonTime_ > 1.2)
    {
        if (heard && s_.sonar != 2)
        {
            s_.sonar = 2;
            say(kSonarReady, signal);
        }
        else if (!heard && s_.sonar == 1)
            lost("the microphone does not hear the tone");
        sonGone_ = steady < 0.2f ? sonGone_ + 1 : 0;
        if (s_.sonar == 2 && sonGone_ > 250) // a loud noise covers it for a moment
            lost("the microphone lost the tone");
    }

    // Each bin against its own stillness
    float best = 0, ratio = 0, beside = 0, sumUp = 0, sumDown = 0;
    std::size_t peak = 0;
    bool near = true;
    for (std::size_t b = 0; b < kSonBins; ++b)
    {
        sonBin_[b] += (up[b] - sonBin_[b]) * 0.4f;
        sonBin_[b + kSonBins] += (down[b] - sonBin_[b + kSonBins]) * 0.4f;
    }
    for (int side = 0; side < 2; ++side)
        for (std::size_t b = 0; b < kSonBins; ++b)
        {
            const std::size_t i = b + at(side) * kSonBins;
            const float v = sonBin_[i];
            if (sonTime_ < 0.5)
                sonFloor_[i] += (v - sonFloor_[i]) * 0.1f;
            else
                sonFloor_[i] += (v - sonFloor_[i]) * (v < sonFloor_[i] ? 0.03f : s_.handMoving ? 0.0003f : 0.004f);
            const float over = std::max(0.0f, v - sonFloor_[i] * 2);
            (side ? sumDown : sumUp) += over;
            const float wide = sonBin_[i] + (b > 0 ? sonBin_[i - 1] : 0) + (b + 1 < kSonBins ? sonBin_[i + 1] : 0);
            const float still = sonFloor_[i] + (b > 0 ? sonFloor_[i - 1] : 0) + (b + 1 < kSonBins ? sonFloor_[i + 1] : 0);
            if (over > 0 && wide - still > best)
            {
                best = wide - still;
                ratio = wide / (still + 1e-20f);
                beside = wide / (3 * sonOff_ + 1e-20f);
                peak = b;
                near = side == 0;
            }
        }
    const float win = near ? sumUp : sumDown, lose = near ? sumDown : sumUp;
    const bool loud = db(ratio) > threshold(kSonar, 7) && beside > 4; // a clap or an "s" sounds beside the tones too
    const bool one = win > lose * 2.5f; // all of it moves the same way
    const bool moves = s_.sonar == 2 && loud && one;
    float hz = 0, weight = 0;
    for (std::size_t b = peak > 2 ? peak - 2 : 0; b < std::min(at(kSonBins), peak + 3); ++b)
    {
        const std::size_t i = b + (near ? 0 : kSonBins);
        const float over = std::max(0.0f, sonBin_[i] - sonFloor_[i] * 2);
        hz += over * static_cast<float>(b + kSonFirst) * 12.5f;
        weight += over;
    }
    const float speed = weight > 0 ? (near ? 1.0f : -1.0f) * hz / weight * 343 / (2 * static_cast<float>(opt_[kSonarFrequency] + 800)) * 100 : 0; // cm a second, nearer is above 0
    if (moves)
    {
        sonQuiet_ = 0;
        sonSpeed_ += (speed - sonSpeed_) * 0.35f;
        ++sonRun_;
    }
    else
    {
        sonQuiet_ += 0.01f;
        sonSpeed_ *= 0.75f;
        sonRun_ = std::max(0, sonRun_ - 1);
    }
    sonRun_ = std::min(sonRun_, 12);
    s_.handMoving = sonRun_ >= 4 && sonQuiet_ < 0.08f;
    s_.handSpeed = s_.handMoving ? sonSpeed_ : 0;
    const float range = static_cast<float>(opt_[kSonarRange]);
    if (moves && sonRun_ >= 3)
    {
        if (s_.handTravel * sonSpeed_ < 0) // it turned round
        {
            sonPush_ = s_.handTravel = 0;
            sonFired_ = false;
        }
        const float step = sonSpeed_ * 0.01f;
        sonPush_ += step;
        s_.handTravel += step;
        s_.handPosition = std::min(1.0f, std::max(-1.0f, s_.handPosition + step / (range * 0.5f))); // a slider that goes along at its ends
    }
    else if (sonQuiet_ > 0.25f)
    {
        sonPush_ = s_.handTravel = 0;
        sonFired_ = false;
        if (sonQuiet_ > 1.5f)
            s_.handPosition = std::fabs(s_.handPosition) < 0.001f ? 0 : s_.handPosition * 0.97f;
    }
    if (sonCool_ > 0)
        --sonCool_;
    if (std::fabs(sonPush_) > range * 0.3f && !sonFired_ && sonCool_ == 0 && !s_.ignoring)
    {
        say(sonPush_ > 0 ? kHandNear : kHandAway, std::fabs(sonSpeed_));
        sonFired_ = true; // once for each movement
        sonCool_ = 20;
    }
}

} // namespace breath
