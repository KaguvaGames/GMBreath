// Claps: single ones, rows, the tempo and patterns
#include "br_engine.h"
#include "br_math.h"

#include <algorithm>
#include <cmath>

namespace breath
{

void Engine::clap(const float* x)
{
    const float need = threshold(kClap, 13);
    for (int ms = 0; ms < 10; ++ms)
    {
        double hi = 0;
        for (int i = 0; i < 48; ++i)
        {
            const double h = clapHigh_.run(static_cast<double>(x[ms * 48 + i]) + 1e-18);
            hi += h * h;
        }
        const float e = static_cast<float>(hi / 48) + 1e-10f;
        env_[at(envPos_ % kEnv)] = e;
        if (onset_ < 0)
        {
            // Jumps up within 3 ms, far above what was there
            const auto back = [&](long long ago) { return envPos_ >= ago ? env_[at((envPos_ - ago) % kEnv)] : 1e-10f; };
            const float before = std::max(envBack_, std::max(back(4), back(5)));
            if (s_.settled && envPos_ >= clapCool_ && db(e) - db(before) > need && e > 1e-8f)
            {
                onset_ = envPos_;
                onsetBack_ = envBack_;
                onsetBand_.fill(0);
                onsetUnder_.fill(0);
            }
            envBack_ += (e - envBack_) * (e < envBack_ ? 0.06f : 0.02f);
        }
        ++envPos_;
        if (onset_ >= 0 && envPos_ - onset_ >= 75)
            judgeClap();
    }
    if (onset_ >= 0 && envPos_ - onset_ <= 34)
    {
        for (std::size_t b = 0; b < kBands; ++b)
            onsetUnder_[b] = std::max(onsetUnder_[b], under(b));
        // the loudest spectrum of the steps after the bang
        float now = 0, was = 0;
        for (std::size_t b = 8; b <= 17; ++b)
        {
            now += band_[b];
            was += onsetBand_[b];
        }
        if (now > was)
            onsetBand_ = band_;
    }
    s_.clapSince = lastClap_ < 0 ? 1e9f : static_cast<float>(s_.time - static_cast<double>(lastClap_) * 0.001);
    if (!row_.empty() && onset_ < 0 && s_.time - row_.back() > opt_[kClapGap] + 0.03)
        finishClaps();
}

// 75 ms after a bang: was it short, and was it a clap?
void Engine::judgeClap()
{
    const auto env = [&](long long i) { return env_[at((onset_ + i) % kEnv)]; };
    float top = 0, sum = 0, late = 0;
    int when = 0;
    for (int i = 0; i < 12; ++i)
        if (env(i) > top)
        {
            top = env(i);
            when = i;
        }
    for (int i = 0; i < 30; ++i)
        sum += env(i);
    for (int i = 60; i < 75; ++i)
        late += env(i) / 15;
    // A clap near the microphone is cut off at the top, so the room rings louder beside it: less has to be lost then
    const float cut = clamp01((db(top) + 10) / 5);
    const float gone = std::pow(10.0f, -(10 - 5 * cut) / 10);
    int fall = 75; // ms until it has lost 10 dB (5 when it is cut off) for good
    for (int i = 74; i > when && env(i) < top * gone; --i)
        fall = i - when;
    float body = 0, boom = 0, air = 0, best = 0;
    int wide = 0; // heard over the room in how many of the bands a clap fills
    const float need = threshold(kClap, 13);
    for (std::size_t b = 0; b < kBands; ++b)
    {
        const float v = onsetBand_[b];
        if (b <= 4)
            boom += v;
        else if (b >= 8 && b <= 17)
        {
            body += v;
            best = std::max(best, v);
        }
        else if (b >= 18)
            air += v;
        if (b >= 8 && b <= 18 && db(v) - db(onsetUnder_[b]) > need - 5)
            ++wide;
    }
    const bool isShort = fall <= 58 && db(top) - db(late) > 11 - 5.5f * cut;
    // 1 ms: a key or a mouse button. A clap right beside a real iPhone was nearly as short (1 to 6 dB over 30 ms; it had to be 5
    // before), but 60 ms later the room still rang 28 to 40 dB down. A short bang counts only so: keys leave no room (over 44 dB
    // down), and a "p" or "t" in speech goes on (under 25)
    const float ring = db(top) - db(late);
    const bool isClick = db(sum) - db(top) < 1 || (db(sum) - db(top) < 5 && (ring > 44 || ring < 25));
    const bool isBroad = wide >= 8 && db(best) - db(body) < -1.6f;
    const bool isBright = db(body) - db(boom) > 1 && db(body) - db(air) > -5;
    const bool isSpeech = hops_ - lastVoiced_ < 25 && db(body) < db(voicedLevel_) + 8;
    lastFall = fall;
    lastWide = wide;
    lastWhy = (isShort ? 0 : 1) | (isClick ? 2 : 0) | (isBroad ? 0 : 4) | (isBright ? 0 : 8) | (isSpeech ? 16 : 0);
    const bool ok = lastWhy == 0 && !s_.ignoring && !s_.blowing && task_ != kRoom;
    if (ok)
    {
        const double time = static_cast<double>(onset_) * 0.001;
        row_.push_back(time);
        lastClap_ = onset_;
        ++s_.clapTotal;
        s_.claps = static_cast<int>(row_.size());
        s_.clapStrength = clamp01((db(top) + 42) / 40);
        if (row_.size() >= 2)
        {
            // the tempo: the middle one of the last gaps
            std::vector<double> gaps;
            for (std::size_t i = row_.size() > 6 ? row_.size() - 5 : 1; i < row_.size(); ++i)
                gaps.push_back(row_[i] - row_[i - 1]);
            std::sort(gaps.begin(), gaps.end());
            s_.tempo = static_cast<float>(60 / gaps[gaps.size() / 2]);
        }
        Event e;
        e.type = kClapHeard;
        e.age = s_.time - time;
        e.value = s_.clapStrength;
        e.count = s_.claps;
        emit(e);
    }
    clapCool_ = onset_ + (ok ? 95 : 76);
    envBack_ = std::max(onsetBack_, late);
    onset_ = -1;
    if (row_.size() >= 64)
        finishClaps();
}

void Engine::finishClaps()
{
    Event e;
    e.type = kClapsEnd;
    e.count = static_cast<int>(row_.size());
    e.age = s_.time - row_.back();
    e.duration = row_.back() - row_.front();
    e.value = e.count > 1 ? s_.tempo : 0;
    // Patterns: the same gaps, at any speed
    const Pattern* best = nullptr;
    double bestError = 0.3;
    for (const Pattern& p : patterns_)
    {
        if (p.gaps.size() + 1 != row_.size() || e.duration <= 0)
            continue;
        double total = 0, worst = 0;
        for (const float g : p.gaps)
            total += g;
        for (std::size_t i = 0; i < p.gaps.size(); ++i)
            worst = std::max(worst, std::fabs((row_[i + 1] - row_[i]) / e.duration / (p.gaps[i] / total) - 1));
        if (worst < bestError)
        {
            best = &p;
            bestError = worst;
        }
    }
    if (best)
    {
        double steps = 0;
        for (const float g : best->gaps)
            steps += g;
        Event q = e;
        q.type = kClapPattern;
        q.name = e.name = best->name;
        q.value = 60 * steps / e.duration; // steps of the pattern a minute
        emit(q);
    }
    emit(e);
    row_.clear();
    s_.claps = 0;
}

bool Engine::addPattern(const std::string& name, const std::string& text, std::string& error)
{
    Pattern p{name, {}};
    int gap = 0;
    bool seen = false;
    for (const char c : text)
    {
        if (c == ' ' || c == '|')
            continue;
        const bool hit = c == 'x' || c == 'X';
        if (!hit && c != '.' && c != '-')
        {
            error = "a pattern has x for a clap and . for a step without one, like \"x.x.xxx\"";
            return false;
        }
        if (hit)
        {
            if (seen)
                p.gaps.push_back(static_cast<float>(gap));
            seen = true;
            gap = 0;
        }
        ++gap;
    }
    if (p.gaps.empty() || p.gaps.size() > 63)
    {
        error = "a pattern needs 2 to 64 claps";
        return false;
    }
    removePattern(name);
    patterns_.push_back(std::move(p));
    return true;
}

bool Engine::removePattern(const std::string& name)
{
    const auto it = std::find_if(patterns_.begin(), patterns_.end(), [&](const Pattern& p) { return p.name == name; });
    if (it == patterns_.end())
        return false;
    patterns_.erase(it);
    return true;
}

} // namespace breath
