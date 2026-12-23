// The recogniser without GameMaker: made-up sounds in, events out.
//   core_test                  the checks
//   core_test wav <file>...    the events of recordings (mono or stereo, 16 bits), for a look by hand
//   core_test -v               the checks, with the numbers behind them
#include "br_air.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <string>
#include <vector>

using namespace breath;

static int passed = 0, failed = 0;
static bool verbose = false;
static void check(bool ok, const std::string& what)
{
    ++(ok ? passed : failed);
    if (!ok || verbose)
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what.c_str());
}
static const char* kNames[] = {"Started", "Stopped", "Failed", "Calibrated", "BlowStart", "BlowEnd", "Clap", "ClapsEnd", "Pattern", "VoiceStart", "VoiceEnd", "Vowel", "SonarReady", "SonarUnavailable", "HandNear", "HandAway"};

struct Run
{
    Engine e;
    Air air;
    std::vector<Event> events;
    bool reference = true;
    std::uint32_t seed = 1;
    std::function<void()> each;
    Run() { air.reset(); quiet(1); }
    void seconds(double s)
    {
        for (int i = 0; i < static_cast<int>(std::lround(s * 100)); ++i)
        {
            float mic[kHop], ref[kHop];
            air.render(mic, ref, kHop, e.enabled(kSonar) ? e.get(kSonarVolume) : 0, e.get(kSonarFrequency));
            e.process(mic, reference ? ref : nullptr);
            for (Event& v : e.takeEvents())
                events.push_back(v);
            if (each)
                each();
        }
    }
    void quiet(double s) { seconds(s); }
    void play(Made m, double after = 0.8)
    {
        air.add(m, seed++);
        seconds(m.seconds + after);
    }
    int count(int type) const
    {
        int n = 0;
        for (const Event& v : events)
            n += v.type == type;
        return n;
    }
    const Event* last(int type) const
    {
        for (std::size_t i = events.size(); i-- > 0;)
            if (events[i].type == type)
                return &events[i];
        return nullptr;
    }
    std::string list() const
    {
        std::string s;
        for (const Event& v : events)
        {
            char b[96];
            std::snprintf(b, sizeof b, " %s@%.2f(%.2f,%d,%d)", kNames[v.type], v.time, v.value, v.count, v.vowel);
            s += b;
        }
        return s;
    }
};

static Made made(int sound, double seconds, double strength = 0.6, double pitch = 0, int vowel = 0, double mouth = 1)
{
    Made m;
    m.sound = sound;
    m.seconds = seconds;
    m.strength = strength;
    m.pitch = pitch;
    m.vowel = vowel;
    m.mouth = mouth;
    return m;
}

static void blows()
{
    for (double strength : {0.35, 0.5, 0.7, 0.9, 1.0})
        for (std::uint32_t seed = 1; seed <= 6; ++seed)
        {
            Run r;
            r.seed = seed * 10;
            float peak = 0;
            r.each = [&] { peak = std::max(peak, r.e.state().blow); };
            r.play(made(kBlowing, 1.0, strength));
            const Event* end = r.last(kBlowEnd);
            check(r.count(kBlowStart) == 1 && r.count(kBlowEnd) == 1 && end->duration > 0.8 && end->duration < 1.25, "blow " + std::to_string(strength) + " seed " + std::to_string(seed) + r.list());
            check(r.count(kClapHeard) == 0 && r.count(kVoiceStart) == 0, "a blow is no clap and no voice" + r.list());
        }
    float before = -1;
    for (double strength : {0.4, 0.55, 0.7, 0.85, 1.0})
    {
        Run r;
        r.air.add(made(kBlowing, 1.5, strength), 5);
        r.seconds(1);
        check(r.e.state().blow > before + 0.04f || r.e.state().blow > 0.99f, "stronger blow, higher strength: " + std::to_string(strength) + " -> " + std::to_string(r.e.state().blow));
        before = r.e.state().blow;
    }
    Run r;
    for (int i = 0; i < 5; ++i)
        r.play(made(kBlowing, 0.35, 0.7), 0.4);
    check(r.count(kBlowStart) == 5 && r.count(kBlowEnd) == 5, "five short puffs" + r.list());
    Run l;
    l.play(made(kFan, 20, 0.6), 2);
    check(l.count(kBlowStart) <= 1, "a fan that starts is at most one long blow" + l.list());
    l.events.clear();
    l.play(made(kBlowing, 1, 0.8));
    check(l.count(kBlowStart) == 1, "a blow after the fan" + l.list());
}

static void claps()
{
    for (double strength : {0.45, 0.6, 0.8, 1.0})
        for (std::uint32_t seed = 1; seed <= 6; ++seed)
        {
            Run r;
            r.seed = seed * 10;
            r.play(made(kClapping, 0.07, strength));
            check(r.count(kClapHeard) == 1 && r.count(kClapsEnd) == 1 && r.last(kClapsEnd)->count == 1, "one clap " + std::to_string(strength) + " seed " + std::to_string(seed) + r.list() + " why " + std::to_string(r.e.lastWhy) + " fall " + std::to_string(r.e.lastFall) + " wide " + std::to_string(r.e.lastWide));
            check(r.count(kBlowStart) == 0 && r.count(kVoiceStart) == 0, "a clap is no blow and no voice" + r.list());
        }
    for (double hall : {0.0, 0.5, 1.0}) // rooms that ring
        for (double strength : {0.45, 0.6, 0.75})
        {
            int heard = 0;
            for (std::uint32_t seed = 1; seed <= 40; ++seed)
            {
                Run r;
                r.seed = seed * 7;
                Made m = made(kClapping, 0.45, strength, 60);
                m.hall = hall;
                r.play(m, 0.3);
                heard += r.count(kClapHeard) == 1;
            }
            check(heard >= 39, "claps in a room that rings " + std::to_string(hall) + ", " + std::to_string(strength) + ": " + std::to_string(heard) + " of 40");
        }
    for (double strength : {0.45, 0.6, 0.8, 1.0}) // right beside a phone: one short burst (a real iPhone 13 missed most of them)
    {
        int ones = 0, pairs = 0;
        for (std::uint32_t seed = 1; seed <= 20; ++seed)
        {
            Run r;
            r.seed = seed * 13;
            Made m = made(kClapping, 0.3, strength, 60); // one clap, and the room after it
            m.close = true;
            r.play(m);
            ones += r.count(kClapHeard) == 1;
            Run q;
            q.seed = seed * 17;
            m = made(kClapping, 0.3, strength, 300); // two claps 0.2 s apart
            m.close = true;
            q.play(m);
            pairs += q.count(kClapsEnd) == 1 && q.last(kClapsEnd)->count == 2;
        }
        check(ones >= 19 && pairs >= 19, "claps beside a phone " + std::to_string(strength) + ": " + std::to_string(ones) + " single, " + std::to_string(pairs) + " pairs of 20");
    }
    for (double tempo : {90.0, 120.0, 180.0, 300.0})
    {
        Run r;
        const double gap = 60 / tempo;
        r.e.set(kClapGap, 0.9);
        r.play(made(kClapping, 7.5 * gap + 0.07, 0.8, tempo), 1.2);
        const Event* e = r.last(kClapsEnd);
        check(r.count(kClapHeard) == 8 && e && e->count == 8 && std::fabs(e->value - tempo) < tempo * 0.04, "eight claps at " + std::to_string(tempo) + r.list());
    }
    Run r;
    std::string error;
    check(r.e.addPattern("double", "xx", error) && r.e.addPattern("rock", "x.x.xxx", error) && r.e.addPattern("even", "xxxxx", error), "patterns");
    check(!r.e.addPattern("bad", "x?x", error) && !error.empty() && !r.e.addPattern("one", "x", error), "bad patterns are refused");
    for (double step : {0.14, 0.2, 0.26})
    {
        r.events.clear();
        for (const double wait : {2 * step, 2 * step, step, step, 0.0})
        {
            Made m = made(kClapping, 0.07, 0.8);
            r.air.add(m, r.seed++);
            if (wait > 0)
                r.air.add(made(kQuiet, wait - 0.07), 1);
        }
        r.seconds(7 * step + 1);
        check(r.count(kClapPattern) == 1 && r.last(kClapPattern)->name == "rock" && std::fabs(r.last(kClapPattern)->value * step / 60 - 1) < 0.05, "x.x.xxx, a step of " + std::to_string(step) + r.list());
    }
    r.events.clear();
    r.play(made(kClapping, 0.5, 0.8, 200), 1);
    check(r.count(kClapPattern) == 1 && r.last(kClapPattern)->name == "double", "a double clap" + r.list());
}

static void vowels()
{
    const char* letters = "aeiou";
    int right = 0, all = 0;
    for (double mouth : {1.0, 1.17, 1.32})
        for (double higher : {0.85, 1.0, 1.25, 1.5})
            for (int v = 0; v < kVowels; ++v)
            {
                Run r;
                r.seed = static_cast<std::uint32_t>(v + 1);
                const double f0 = 125 * std::pow(mouth, 2.2) * higher;
                r.air.add(made(kSinging, 1.2, 0.6, f0, v, mouth), 3);
                r.seconds(1);
                const State s = r.e.state();
                ++all;
                right += s.vowel == v;
                char b[200];
                std::snprintf(b, sizeof b, "%c, mouth %.2f, %.0f Hz -> %c x %.2f y %.2f sure %.2f pitch %.1f", letters[v], mouth, f0, s.vowel < 0 ? '-' : letters[s.vowel], static_cast<double>(s.vowelX), static_cast<double>(s.vowelY), static_cast<double>(s.vowelSure), static_cast<double>(s.pitch));
                check(s.voiced && std::fabs(s.pitch / f0 - 1) < 0.03, std::string("pitch ") + b);
                if (verbose || s.vowel != v)
                    std::printf("     vowel %s\n", b);
                r.seconds(1);
                check(r.count(kVoiceStart) == 1 && r.count(kVoiceEnd) == 1 && r.count(kBlowStart) == 0 && r.count(kClapHeard) == 0, "one voice, nothing else" + r.list());
            }
    std::printf("vowels right without calibration: %d of %d\n", right, all);
    check(right >= all * 8 / 10, "8 of 10 vowels right");

    // the axes are smooth: sliding from i to a to u
    Run r;
    float jump = 0, lastX = 0, lastY = 0;
    r.air.add(made(kSinging, 1, 0.6, 150, 2), 1);
    r.seconds(0.6);
    lastX = r.e.state().vowelX;
    lastY = r.e.state().vowelY;
    r.each = [&] {
        jump = std::max(jump, std::max(std::fabs(r.e.state().vowelX - lastX), std::fabs(r.e.state().vowelY - lastY)));
        lastX = r.e.state().vowelX;
        lastY = r.e.state().vowelY;
    };
    r.seconds(0.3);
    check(jump < 0.08f, "a held vowel stays still: " + std::to_string(jump));

    // loudness and the pitch axis
    Run p;
    p.air.add(made(kSinging, 1, 0.8, 150, 0), 1);
    p.seconds(0.9);
    const float loud = p.e.state().loudness;
    p.seconds(0.6);
    p.air.add(made(kSinging, 1, 0.35, 190, 0), 1);
    p.seconds(0.9);
    check(p.e.state().loudness < loud - 0.2f, "quieter voice: " + std::to_string(loud) + " -> " + std::to_string(p.e.state().loudness));
    check(p.e.state().pitchAxis > 0.3f, "higher voice, axis up: " + std::to_string(p.e.state().pitchAxis));
    p.seconds(1.5);
    check(p.e.state().loudness == 0 && p.e.state().vowelX == 0, "the axes go back to the middle");

    // a player whose vowels are elsewhere shows them
    Run c;
    for (int v = 0; v < kVowels; ++v)
    {
        check(c.e.calibrate(Engine::kVowelTask, v, 1), "calibrating");
        c.play(made(kSinging, 1.4, 0.6, 210, v, 1.17), 0.6);
        check(c.last(kCalibrated) && c.last(kCalibrated)->value == 1, "vowel shown" + c.list());
        c.events.clear();
    }
    for (int v = 0; v < kVowels; ++v)
    {
        c.air.add(made(kSinging, 1, 0.6, 235, v, 1.17), 9);
        c.seconds(0.8);
        check(c.e.state().vowel == v, "the player's own " + std::string(1, letters[v]) + " x " + std::to_string(c.e.state().vowelX) + " y " + std::to_string(c.e.state().vowelY));
        c.seconds(0.8);
    }
    check(c.e.calibrate(Engine::kVowelTask, 0, 0.5) && !c.e.calibrate(Engine::kRoom, 0, 1), "one calibration at a time");
    c.seconds(7);
    check(c.last(kCalibrated)->value == 0 && !c.last(kCalibrated)->name.empty(), "nobody sang: " + c.last(kCalibrated)->name);
}

static void falseAlarms()
{
    const auto none = [](Run& r, const char* what, int seconds, int sound, double strength, double mouth, int allowedBlows, int allowedClaps) {
        r.events.clear();
        r.play(made(sound, seconds, strength, 0, 0, mouth));
        char b[160];
        std::snprintf(b, sizeof b, "%s, %d s, strength %.2f: %d blows, %d claps, %d voices", what, seconds, strength, r.count(kBlowStart), r.count(kClapHeard), r.count(kVoiceStart));
        if (!verbose)
            std::printf("     %s\n", b);
        check(r.count(kBlowStart) <= allowedBlows && r.count(kClapHeard) <= allowedClaps, b);
    };
    for (double s : {0.4, 0.7, 0.95})
    {
        Run r;
        none(r, "talk, a man", 60, kTalking, s, 1, 0, 0);
        none(r, "talk, a woman", 60, kTalking, s, 1.17, 0, 0);
        none(r, "talk, a child", 60, kTalking, s, 1.35, 0, 0);
        none(r, "wind", 30, kWindy, s, 1, 0, 0);
        check(r.count(kVoiceStart) == 0, "wind has no voice");
        none(r, "music in the room", 60, kMusic, s, 1, 0, 0);
        none(r, "shh", 2, kShh, s, 1, 0, 0);
        none(r, "knocks", 4, kKnock, s, 1, 0, 0);
        none(r, "keys", 10, kClick, s, 1, 0, 0);
    }
    Run quiet;
    quiet.seconds(60);
    check(quiet.events.empty(), "a minute of a quiet room" + quiet.list());
}

static void speakers()
{
    // the game's own music and effects, with the reference
    for (double s : {0.6, 0.9})
        for (int sound : {kMusic, kClapping, kBlowing, kTalking})
        {
            Run r;
            Made warm = made(kMusic, 6, s);
            warm.speakers = true;
            r.play(warm);
            const int lag = r.e.lag();
            check(lag >= 2 && lag <= 7, "the echo's delay is learnt: " + std::to_string(lag));
            r.events.clear();
            Made m = made(sound, 12, s);
            m.speakers = true;
            r.play(m);
            check(r.count(kBlowStart) == 0 && r.count(kClapHeard) == 0 && r.count(kVoiceStart) <= (sound == kTalking || sound == kMusic ? 1 : 0), "from the game itself: sound " + std::to_string(sound) + " " + std::to_string(s) + r.list());
        }
    // the player is still heard over it
    Run r;
    Made m = made(kMusic, 20, 0.5);
    m.speakers = true;
    // two things at once: the air plays one after the other, so the music is mixed here by hand
    std::vector<float> music = makeSound(m, 3), clap = makeSound(made(kClapping, 0.07, 0.95), 4), blow = makeSound(made(kBlowing, 1, 1.0), 5);
    Engine e;
    int claps = 0, blows = 0;
    Random rnd(5);
    for (std::size_t h = 0; h < 2000; ++h)
    {
        float mic[kHop], ref[kHop];
        for (std::size_t i = 0; i < kHop; ++i)
        {
            const std::size_t t = h * kHop + i;
            ref[i] = t < music.size() ? music[t] : 0;
            double v = (t >= 2400 ? music[t - 2400] * 0.15 : 0) + rnd.bell() * 0.0003;
            for (const double at : {8.3, 9.3, 10.4})
            {
                const std::size_t k = static_cast<std::size_t>(at * kRate);
                if (t >= k && t < k + clap.size())
                    v += clap[t - k];
            }
            const std::size_t k = 14 * kRate;
            if (t >= k && t < k + blow.size())
                v += blow[t - k];
            mic[i] = static_cast<float>(v);
        }
        e.process(mic, ref);
        for (const Event& q : e.takeEvents())
        {
            claps += q.type == kClapHeard;
            blows += q.type == kBlowStart;
        }
    }
    check(claps == 3 && blows == 1, "over the game's music: " + std::to_string(claps) + " of 3 claps, " + std::to_string(blows) + " of 1 blow");

    // without a reference: ignore() for a moment, and calibrating with the music on
    Run q;
    q.reference = false;
    q.e.ignore(1.5);
    q.play(made(kClapping, 1.2, 0.8, 200), 0.5);
    check(q.events.empty(), "ignored for a moment" + q.list());
    q.play(made(kClapping, 0.07, 0.8));
    check(q.count(kClapHeard) == 1, "and then heard again" + q.list());
    Run c;
    c.reference = false;
    c.e.calibrate(Engine::kRoom, 0, 5);
    c.play(made(kMusic, 6, 0.3), 0);
    check(c.last(kCalibrated) && c.last(kCalibrated)->value == 1, "the room is calibrated" + c.list());
    c.events.clear();
    c.play(made(kMusic, 20, 0.3));
    check(c.count(kVoiceStart) + c.count(kClapHeard) + c.count(kBlowStart) == 0, "music that was there at the calibration" + c.list());
    c.events.clear();
    c.play(made(kClapping, 0.07, 0.95));
    c.play(made(kBlowing, 1, 0.95));
    check(c.count(kClapHeard) == 1 && c.count(kBlowStart) == 1, "the player is still heard" + c.list());
}

static void hands()
{
    struct Place { const char* name; double hand, straight, drift, room; };
    for (const Place& p : {Place{"a phone", -28, -50, 0, -70}, Place{"a weak echo", -30, -56, 0, -70}, Place{"a laptop, other clock", -30, -45, 60, -65}, Place{"a loud room", -28, -50, 0, -50}})
    {
        Run r;
        r.air.hand = p.hand;
        r.air.straight = p.straight;
        r.air.drift = p.drift;
        r.air.room = p.room;
        r.seconds(15);
        r.events.clear();
        r.e.enable(kSonar, true);
        r.seconds(3);
        check(r.count(kSonarReady) == 1 && r.count(kSonarUnavailable) == 0, std::string(p.name) + ": the tone is heard" + r.list() + " signal " + std::to_string(r.e.state().sonarSignal));
        for (double speed : {0.4, 0.7, 1.2})
        {
            r.events.clear();
            float fastest = 0, travel = 0;
            r.each = [&] { fastest = std::max(fastest, r.e.state().handSpeed); travel = std::max(travel, r.e.state().handTravel); };
            r.play(made(kHandComes, speed));
            const int a = r.count(kHandNear), wrongA = r.count(kHandAway);
            r.each = [&] { fastest = std::max(fastest, -r.e.state().handSpeed); };
            const float first = fastest;
            fastest = 0;
            r.play(made(kHandGoes, speed));
            char b[256];
            std::snprintf(b, sizeof b, "%s: a hand in %.1f s: near %d (wrong %d), away %d, %.0f and %.0f cm/s (true %.0f), travel %.0f of 22 cm", p.name, speed, a, wrongA, r.count(kHandAway), static_cast<double>(first), static_cast<double>(fastest), 22 / speed * kPi / 2, static_cast<double>(travel));
            const bool weak = p.straight < -55 || p.room > -60; // too weak or too loud to be sure: but never the wrong way
            if (weak)
                std::printf("     %s\n", b);
            check(wrongA == 0 && r.count(kHandAway) <= 1 && r.count(kHandNear) == a && (weak || (a == 1 && r.count(kHandAway) == 1)), b);
            if (!weak)
                check(first > 22 / speed * 1.1 && first < 22 / speed * 2.1, std::string("the speed is about right: ") + b);
        }
        r.each = nullptr;
        // sounds must not look like hands
        r.events.clear();
        r.play(made(kTalking, 30, 0.8));
        r.play(made(kClapping, 10, 0.9, 150));
        r.play(made(kBlowing, 3, 0.9));
        r.play(made(kMusic, 20, 0.8));
        r.play(made(kShh, 2, 0.8));
        r.quiet(20);
        check(r.count(kSonarUnavailable) == 0, std::string(p.name) + ": noise does not end the sonar");
        r.air.straight = -110; // headphones are plugged in
        r.seconds(6);
        check(r.count(kSonarUnavailable) == 1 && r.e.state().sonar == 3, std::string(p.name) + ": the tone is gone");
        check(r.count(kHandNear) + r.count(kHandAway) == 0, std::string(p.name) + ": no hand in other sounds: " + std::to_string(r.count(kHandNear) + r.count(kHandAway)));
    }
    Run deaf; // a headset, or a microphone that cuts at 16 kHz
    deaf.air.straight = -110;
    deaf.e.enable(kSonar, true);
    deaf.seconds(4);
    check(deaf.count(kSonarReady) == 0 && deaf.count(kSonarUnavailable) == 1 && deaf.e.state().sonar == 3, "a device that can't says so" + deaf.list());
    Run gaps; // a microphone that does not hear the tones and is switched off now and then
    gaps.air.straight = -110;
    gaps.e.enable(kSonar, true);
    for (int i = 0; i < 12; ++i)
    {
        gaps.play(made(i % 3 == 0 ? kShh : i % 3 == 1 ? kClapping : kBlowing, 0.6, 0.9), 0.1);
        const float nothing[kHop] = {};
        for (int h = 0; h < 80; ++h)
            gaps.e.process(nothing, nullptr);
    }
    gaps.seconds(0.1);
    check(gaps.count(kSonarReady) == 0, "silence between sounds is no tone" + gaps.list());
    Run both; // blow, clap and voice go on working with the tones on
    both.e.enable(kSonar, true);
    both.seconds(2);
    both.play(made(kBlowing, 1, 0.7));
    both.play(made(kClapping, 0.07, 0.8));
    both.play(made(kSinging, 0.8, 0.6));
    check(both.count(kBlowStart) == 1 && both.count(kClapHeard) == 1 && both.count(kVoiceStart) == 1, "the rest works beside the sonar" + both.list());
}

static void odd()
{
    Engine e;
    float bad[kHop];
    for (int k = 0; k < 4; ++k)
    {
        for (float& v : bad)
            v = k == 0 ? NAN : k == 1 ? INFINITY : k == 2 ? 1e30f : 1.0f;
        for (int i = 0; i < 200; ++i)
            e.process(bad, i % 2 ? bad : nullptr);
    }
    const State s = e.state();
    check(std::isfinite(s.level) && std::isfinite(s.vowelX) && std::isfinite(s.blow) && std::isfinite(s.handPosition), "broken samples don't break it");
    Run r;
    r.air.add(made(kBlowing, 1, 0.8), 1);
    r.seconds(0.6);
    r.e.enable(kBlow, false);
    r.seconds(0.01);
    check(r.count(kBlowEnd) == 1 && r.e.state().blow == 0, "switched off in the middle: the blow ends" + r.list());
    Run silent;
    silent.air.room = -200;
    silent.seconds(2);
    silent.play(made(kBlowing, 1, 0.6));
    check(silent.count(kBlowStart) == 1, "digital silence before the blow" + silent.list());
}

static int wav(const char* file)
{
    std::ifstream f(file, std::ios::binary);
    std::vector<char> d((std::istreambuf_iterator<char>(f)), {});
    if (d.size() < 44)
        return 1;
    std::size_t p = 12;
    int channels = 1, rate = 48000, bits = 16;
    while (p + 8 < d.size() && std::memcmp(&d[p], "data", 4))
    {
        std::uint32_t l;
        std::memcpy(&l, &d[p + 4], 4);
        if (!std::memcmp(&d[p], "fmt ", 4))
        {
            std::int16_t s;
            std::memcpy(&s, &d[p + 10], 2);
            channels = s;
            std::memcpy(&rate, &d[p + 12], 4);
            std::memcpy(&s, &d[p + 22], 2);
            bits = s;
        }
        p += 8 + l + (l & 1);
    }
    if (bits != 16)
        return 1;
    const std::int16_t* x = reinterpret_cast<const std::int16_t*>(&d[p + 8]);
    const std::size_t n = (d.size() - p - 8) / 2 / static_cast<std::size_t>(channels);
    Engine e;
    Air air;
    air.reset();
    std::vector<float> all(kRate); // a second of a quiet room first
    air.render(all.data(), nullptr, kRate, 0, 0);
    for (double t = 0; t < static_cast<double>(n - 2); t += rate / 48000.0)
    {
        const std::size_t i = static_cast<std::size_t>(t);
        const auto at = [&](std::size_t k) { double v = 0; for (int c = 0; c < channels; ++c) v += x[k * static_cast<std::size_t>(channels) + static_cast<std::size_t>(c)]; return v / channels / 32768; };
        all.push_back(static_cast<float>(at(i) + (at(i + 1) - at(i)) * (t - static_cast<double>(i))));
    }
    int seen[16] = {}, time[6] = {}, steps = 0;
    double sumX = 0, sumY = 0, sumP = 0;
    std::string list, vowels;
    for (std::size_t i = 0; i + kHop <= all.size(); i += kHop)
    {
        // REF=1: the file comes out of the game's speakers, the microphone hears it 50 ms later, duller and 12 dB quieter
        float ref[kHop];
        if (std::getenv("REF"))
        {
            static std::vector<float> dull;
            if (i == 0)
            {
                dull.assign(all.size(), 0.0f);
                float v = 0;
                for (std::size_t k = 2400; k < all.size(); ++k)
                {
                    v += ((all[k - 2400] + (k >= 3700 ? all[k - 3700] * 0.4f : 0)) * 0.25f - v) * 0.5f;
                    dull[k] = v;
                }
                dull.swap(all);
                // now all = microphone, dull = speakers
            }
            std::copy_n(&dull[i], kHop, ref);
        }
        for (std::size_t k = 0; k < kHop; ++k)
            all[i + k] += static_cast<float>(((i * 7 + k * 7919) % 101) / 101.0 - 0.5) * 2e-4f;
        e.process(&all[i], std::getenv("REF") ? ref : nullptr);
        for (const Event& v : e.takeEvents())
        {
            ++seen[v.type];
            char b[64];
            if (v.type == kVowel)
                vowels += "aeiou"[v.vowel];
            if (v.type == kBlowStart || v.type == kClapHeard || v.type == kBlowEnd)
            {
                std::snprintf(b, sizeof b, " %s@%.2f(%.2f)", kNames[v.type], v.time - 1 - v.age, v.value);
                if (list.size() < 400)
                    list += b;
                if (v.type == kBlowStart && std::getenv("BLOW"))
                {
                    for (const float q : e.lastBlow)
                    {
                        std::snprintf(b, sizeof b, " %.1f", static_cast<double>(q));
                        list += b;
                    }
                    list += "\n    ";
                }
            }
        }
        if (e.state().voiced && e.state().voiceTime > 0.12f)
        {
            ++steps;
            time[e.state().vowel < 0 ? 5 : e.state().vowel]++;
            sumX += static_cast<double>(e.state().vowelX);
            sumY += static_cast<double>(e.state().vowelY);
            sumP += static_cast<double>(e.state().pitch);
        }
    }
    const char* base = std::strrchr(file, '/');
    if (std::getenv("VOWELS"))
    {
        const double k = std::max(1, steps);
        std::printf("%-30s a%3.0f e%3.0f i%3.0f o%3.0f u%3.0f  x %5.2f y %5.2f  %.0f Hz\n", base ? base + 1 : file, time[0] * 100 / k, time[1] * 100 / k, time[2] * 100 / k, time[3] * 100 / k, time[4] * 100 / k, sumX / k, sumY / k, sumP / k);
        return 0;
    }
    std::printf("%-44s %6.1f s  blows %d claps %d voices %d  vowels %.60s%s\n", base ? base + 1 : file, static_cast<double>(all.size()) / kRate - 1, seen[kBlowStart], seen[kClapHeard], seen[kVoiceStart], vowels.c_str(), list.c_str());
    return 0;
}

int main(int argc, char** argv)
{
    if (argc > 2 && !std::strcmp(argv[1], "wav"))
    {
        for (int i = 2; i < argc; ++i)
            if (wav(argv[i]))
                std::printf("%s: not a 16-bit wav\n", argv[i]);
        return 0;
    }
    if (argc > 2 && !std::strcmp(argv[1], "tape")) // 6 s for a virtual microphone: a blow, two claps, a sung "a"
    {
        std::vector<float> x(static_cast<std::size_t>(kRate) * 6);
        Random r(3);
        for (float& v : x)
            v = static_cast<float>(r.bell() * 0.0004);
        const auto put = [&](double at, const std::vector<float>& s) {
            for (std::size_t i = 0, from = static_cast<std::size_t>(at * kRate); i < s.size() && from + i < x.size(); ++i)
                x[from + i] += s[i];
        };
        put(0.8, makeSound(made(kBlowing, 1, 0.8), 5));
        put(2.8, makeSound(made(kClapping, 0.35, 0.7), 6));
        put(3.2, makeSound(made(kClapping, 0.35, 0.7), 7));
        put(4.4, makeSound(made(kSinging, 1, 0.7, 130, 0), 8));
        std::FILE* f = std::fopen(argv[2], "wb");
        const auto word = [&](std::uint32_t v, int bytes) { std::fwrite(&v, 1, static_cast<std::size_t>(bytes), f); };
        const std::uint32_t size = static_cast<std::uint32_t>(x.size() * 2);
        std::fwrite("RIFF", 1, 4, f); word(36 + size, 4); std::fwrite("WAVEfmt ", 1, 8, f); word(16, 4); word(1, 2); word(1, 2);
        word(kRate, 4); word(kRate * 2, 4); word(2, 2); word(16, 2); std::fwrite("data", 1, 4, f); word(size, 4);
        for (const float v : x)
            word(static_cast<std::uint32_t>(static_cast<std::int32_t>(std::lround(std::max(-1.0f, std::min(1.0f, v)) * 32767))) & 0xFFFF, 2);
        std::fclose(f);
        return 0;
    }
    if (argc > 1 && !std::strcmp(argv[1], "misses")) // how many of many single claps are refused, and why
    {
        for (double hall : {0.0, 0.5, 1.0})
        for (double s : {0.35, 0.6, 0.8, 1.0})
        {
            int why[64] = {}, heard = 0;
            for (std::uint32_t seed = 1; seed <= 300; ++seed)
            {
                Run r;
                r.seed = seed * 7;
                Made m = made(kClapping, 0.45, s);
                m.hall = hall;
                m.pitch = 60;
                r.play(m, 0.3);
                heard += r.count(kClapHeard);
                if (!r.count(kClapHeard))
                {
                    ++why[r.e.lastWhy & 63];
                    if (why[r.e.lastWhy & 63] < 4)
                        std::printf("   why %d fall %d wide %d\n", r.e.lastWhy, r.e.lastFall, r.e.lastWide);
                }
            }
            std::printf("hall %.1f strength %.2f: %d of 300", hall, s, heard);
            for (int i = 0; i < 64; ++i)
                if (why[i])
                    std::printf(", why %d: %d", i, why[i]);
            std::printf("\n");
        }
        return 0;
    }
    verbose = argc > 1 && !std::strcmp(argv[1], "-v");
    const char* only = std::getenv("ONLY");
    if (only)
    {
        Run r;
        if (std::getenv("HAND"))
            r.e.enable(kSonar, true);
        if (std::getenv("SEED"))
            r.seed = static_cast<std::uint32_t>(std::atoi(std::getenv("SEED")));
        const double pitch = std::getenv("PITCH") ? std::atof(std::getenv("PITCH")) : 0;
        r.seconds(3);
        r.play(made(std::atoi(only), std::getenv("LONG") ? std::atof(std::getenv("LONG")) : 12, 0.8, pitch));
        std::printf("%s\n", r.list().c_str());
        return 0;
    }
    blows();
    claps();
    vowels();
    falseAlarms();
    speakers();
    hands();
    odd();
    // the price of a second of sound
    Run r;
    r.e.enable(kSonar, true);
    std::vector<float> x(kRate * 10);
    for (std::size_t i = 0; i < x.size(); i += kHop)
        r.air.render(&x[i], nullptr, kHop, 0.08, 18400);
    const std::vector<float> sung = makeSound(made(kSinging, 10, 0.6), 1);
    for (std::size_t i = 0; i < x.size(); ++i)
        x[i] += sung[i];
    const auto t0 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < x.size(); i += kHop)
        r.e.process(&x[i], &x[i]);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 10;
    std::printf("one second of sound, everything on: %.2f ms\n", ms);
    std::printf("%d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
