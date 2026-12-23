// Made-up sounds, as a microphone would hear them: for games without a microphone at hand, for the demo and for the tests.
// The recogniser (br_engine) shares no code with them.
#pragma once
#include "br_engine.h"

#include <cstdint>
#include <deque>
#include <vector>

namespace breath
{

enum Sound
{
    kQuiet = 0, kBlowing, kClapping, kSinging, kTalking, kWindy, kMusic, kShh, kKnock, kClick, kFan, kApplause, kHandComes, kHandGoes, kSounds
};

struct Made
{
    int sound = kQuiet;
    double seconds = 1;
    double strength = 0.6;  // 0..1: about -45 to -8 dBFS
    double pitch = 0;       // voices, Hz; claps: claps a minute. 0 = a usual one
    int vowel = 0;
    double mouth = 1;       // 1 a man, 1.17 a woman, 1.35 a child
    double hall = 0;        // claps: 0 a room with carpet, 1 a bare one that rings for half a second
    bool close = false;     // claps: right beside a phone, one short burst and little room (as a real iPhone 13 heard them)
    bool speakers = false;  // it comes out of the speakers: the reference hears it first, the microphone its echo
};

class Random
{
public:
    explicit Random(std::uint32_t seed = 1) : s_(seed ? seed : 1) {}
    double next() { s_ ^= s_ << 13; s_ ^= s_ >> 17; s_ ^= s_ << 5; return s_ / 4294967296.0; } // 0..1
    double both() { return next() * 2 - 1; }
    double bell() { return (next() + next() + next() + next() + next() + next() - 3) * 1.414; } // about a normal distribution
private:
    std::uint32_t s_;
};

std::vector<float> makeSound(const Made& m, std::uint32_t seed);

// The air between the speaker, the player and the microphone
class Air
{
public:
    void reset();
    void add(const Made& m, std::uint32_t seed); // after the ones that wait
    double waiting() const; // seconds
    double room = -70;      // dBFS of the quiet room, most of it below 400 Hz
    double hiss = -88;      // dBFS of the microphone's own noise
    double drift = 0;       // the microphone's clock against the speaker's, parts per million (separate devices)
    double echo = -14;      // dB from the speakers to the microphone
    double hand = -28;      // dB of a hand at 15 cm against the tone that comes straight from the speaker
    double straight = -50;  // dB of the tone on its way from speaker to microphone
    // tones: the sonar plays now (volume 0 = off)
    void render(float* mic, float* reference, int n, double toneVolume, double toneBase);
private:
    struct Waiting { Made made; std::vector<float> x; std::size_t at = 0, length = 0; };
    std::deque<Waiting> queue_;
    Random rnd_{77};
    double time_ = 0, distance_ = 30, seen_ = 0, n1_ = 0, n2_ = 0;
    std::vector<float> delay_ = std::vector<float>(4096);
    std::size_t delayAt_ = 0;
    double echoLow_ = 0;
};

} // namespace breath
