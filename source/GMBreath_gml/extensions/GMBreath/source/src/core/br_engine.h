// GMBreath's ears: 48000 Hz mono samples in, states and events out. No threads, no devices, no GameMaker: the same code runs on every
// platform (also as WebAssembly) and in tests/core_test.cpp. Nothing is kept but the last moment of sound and the numbers below.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace breath
{

constexpr int kRate = 48000;
constexpr int kHop = 480; // one step = 10 ms
constexpr int kFft = 1024;
constexpr int kBands = 23;
constexpr int kVowels = 5;
constexpr int kTones = 3;
constexpr double kPi = 3.14159265358979323846;

// The numbers of these enums are the ones in spec.gmidl
enum Detector { kBlow = 0, kClap = 1, kVoice = 2, kSonar = 3, kDetectors = 4 };
enum EventType
{
    kStarted = 0, kStopped, kFailed, kCalibrated,
    kBlowStart, kBlowEnd,
    kClapHeard, kClapsEnd, kClapPattern,
    kVoiceStart, kVoiceEnd, kVowel,
    kSonarReady, kSonarUnavailable, kHandNear, kHandAway
};
enum Option
{
    kSensitivityBlow = 0, kSensitivityClap, kSensitivityVoice, kSensitivitySonar,
    kBlowMinTime, kBlowFull, kClapGap, kVoiceMinTime, kVowelHold, kPitchCenter, kPitchRange, kSmoothing,
    kSonarVolume, kSonarFrequency, kSonarRange, kInputGain, kOptions
};
double optionDefault(int option);
double optionClamp(int option, double value);

struct Event
{
    int type = 0;
    double time = 0;     // seconds of sound since the start
    double age = 0;      // how long ago it happened, in seconds
    double value = 0;    // strength, tempo, speed...
    double duration = 0;
    int count = 0;       // claps in the row; for kCalibrated: the Task
    int vowel = -1;
    std::string name;    // the pattern, or words about a failure
};

struct State
{
    double time = 0;
    float level = -120, noise = -120, peak = -120; // dBFS
    float echo = -120;   // the game's own sound in the microphone, estimated, dBFS
    bool clipping = false, settled = false, ignoring = false, reference = false;
    // blow
    bool blowing = false;
    float blow = 0, blowTime = 0, wind = 0;
    // claps
    int claps = 0, clapTotal = 0;
    float clapStrength = 0, tempo = 0, clapSince = 1e9f;
    // voice
    bool voiced = false, steady = false;
    int vowel = -1;
    float pitch = 0, note = 0, pitchAxis = 0, loudness = 0, vowelX = 0, vowelY = 0, voiceTime = 0, vowelSure = 0;
    std::array<float, kVowels> vowels{};
    // sonar
    int sonar = 0;       // 0 off, 1 listening for its tone, 2 works, 3 can't hear the tone
    bool handMoving = false;
    float handSpeed = 0, handTravel = 0, handPosition = 0, sonarSignal = 0;
};

class Fft
{
public:
    explicit Fft(int n);
    void power(const float* in, float* out); // n real samples -> n/2+1 squared sizes
private:
    int n_;
    std::vector<int> rev_;
    std::vector<float> cos_, sin_, re_, im_;
};

struct Pattern { std::string name; std::vector<float> gaps; };

struct Calibration
{
    bool room = false, blow = false;
    std::array<float, kBands> loud{};  // the loudest the room was, per band (power)
    float blowFull = -14;
    std::array<bool, kVowels> vowelSet{};
    std::array<float, kVowels> vowelX{}, vowelY{};
};

class Engine
{
public:
    Engine();
    void reset(); // a new stream; options, patterns and calibration stay
    void process(const float* hop, const float* reference); // kHop samples; reference: what the speakers play now, or null

    void enable(int detector, bool on);
    bool enabled(int detector) const { return on_[static_cast<std::size_t>(detector)]; }
    void set(int option, double value);
    double get(int option) const { return opt_[static_cast<std::size_t>(option)]; }
    bool addPattern(const std::string& name, const std::string& text, std::string& error);
    bool removePattern(const std::string& name);
    void clearPatterns() { patterns_.clear(); }
    void ignore(double seconds);

    enum Task { kNone, kRoom, kVowelTask, kBlowTask };
    bool calibrate(Task task, int vowel, double seconds); // false: one is running. Ends with a kCalibrated event, value 1 = it worked
    bool calibrating() const { return task_ != kNone; }
    void cancelCalibration() { task_ = kNone; }
    const Calibration& calibration() const { return cal_; }
    void setCalibration(const Calibration& c) { cal_ = c; }

    const State& state() const { return s_; }
    std::vector<Event> takeEvents() { std::vector<Event> e; e.swap(events_); return e; }

    // For the tests: about the last bang. 1 long, 2 click, 4 narrow, 8 dull, 16 speech
    int lastFall = 0, lastWide = 0, lastWhy = 0;
    std::array<float, 8> lastBlow{}; // rumble, middle and hiss over the room, slope, dull, tones, pitch, level
    float tonal() const { return tonal_; }
    float clarity() const { return clarity_; }
    int lag() const { return lag_; }

private:
    void emit(Event e) { e.time = s_.time; events_.push_back(std::move(e)); }
    void say(int type, double value, double age = 0, double duration = 0);
    void spectrum();
    void echo(const float* reference);
    void follow();
    void pitch();
    void blow();
    void clap(const float* hop);
    void judgeClap();
    void finishClaps();
    void voice();
    void vowel();
    void measureVowel();
    void sonar(const float* hop);
    void sonarReset();
    void task();
    float under(std::size_t b) const; // what is always there in a band: the room, the calibration and the game's own sound
    float threshold(int detector, float db) const; // moved by the sensitivity option

    std::array<double, kOptions> opt_{};
    std::array<bool, kDetectors> on_{};
    std::vector<Pattern> patterns_;
    Calibration cal_;
    State s_;
    std::vector<Event> events_;
    long long hops_ = 0, ignoreUntil_ = 0;

    // spectrum
    Fft fft_{kFft};
    std::array<float, kFft> hist_{}, refHist_{}, window_{}, tmp_{};
    std::array<float, kFft / 2 + 1> p_{}, smooth_{}, refP_{};
    std::array<float, kBands> band_{}, floor_{}, snr_{}, echo_{}, gain_{}, slow_{};
    double hpX_ = 0, hpY_ = 0;
    int settle_ = 0;

    // the reference
    static constexpr int kRefHops = 64, kLags = 48;
    std::array<std::array<float, kBands>, kRefHops> ref_{}, refLog_{};
    std::array<float, kLags> lagScore_{};
    std::array<float, kBands> micMean_{}, refMean_{}, micSum_{}, refSum_{};
    int lag_ = 4, refSeen_ = 0;

    // 12 kHz side: pitch and vowels
    static constexpr int kLow = 1024;
    std::array<float, 64> fir_{}, firHist_{};
    std::array<float, kLow> low_{};
    double lhX_ = 0, lhY_ = 0, lhX2_ = 0, lhY2_ = 0;
    float clarity_ = 0, f0_ = 0, tonal_ = 0;
    int voicedHops_ = 0, unvoicedHops_ = 0, jumpHops_ = 0;
    float pitchSlow_ = 0, pitchCenter_ = 0, voiceDb_ = -60, voiceFull_ = -18;
    std::array<float, 256> wave_{}; // one turn of a cosine
    float vx_ = 0, vy_ = 0, rawX_ = 0, rawY_ = 0, rawSure_ = 0;
    int vowelNext_ = -1, vowelHops_ = 0;

    // blow
    float blowDb_ = -60, blowPeak_ = 0, blowTop_ = -120;
    int windHops_ = 0;
    std::array<float, 12> blowHiss_{}; // the hiss of the last steps, dB
    int blowHops_ = 0, quietHops_ = 0, blowLatch_ = 0;
    double blowStart_ = 0;

    // claps: the sound above 900 Hz and below 220 Hz, 1 ms each
    struct Biquad
    {
        double b0 = 0, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
        double run(double x)
        {
            const double y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };
    Biquad clapHigh_;
    static constexpr int kEnv = 256;
    std::array<float, kEnv> env_{};
    long long envPos_ = 0, onset_ = -1, lastClap_ = -1, clapCool_ = 0, lastVoiced_ = -100000;
    float envBack_ = 1e-9f, onsetBack_ = 0, voicedLevel_ = 0;
    std::array<float, kBands> onsetBand_{}, onsetUnder_{};
    std::vector<double> row_; // times of the claps of this row

    // sonar
    struct Tone
    {
        double phase = 0, f = 0;
        float turnR = 0, turnI = 0;
        float wayR = 0, wayI = 0; // the same with every step as long as the others: near 1 for a tone, near 0 for noise, however loud
        std::array<float, 64> re{}, im{};
    };
    std::array<Tone, kTones + 1> tones_{}; // the last one listens beside the tones: noise
    std::array<float, 240> sonWin_{}, sonHist_{};
    long long sonN_ = 0;
    static constexpr int kSonBins = 22, kSonFirst = 2;
    std::array<float, 64> sonShape_{}, sonCos_{}, sonSin_{};
    std::array<float, 2 * kSonBins> sonBin_{}, sonFloor_{}; // nearer, then away
    float sonNoise_ = 0, sonOff_ = 0, sonTone_ = 0, sonSpeed_ = 0, sonQuiet_ = 0, sonPush_ = 0;
    int sonGone_ = 0; // steps without the tone
    double sonTime_ = 0;
    int sonRun_ = 0, sonCool_ = 0;
    bool sonFired_ = false;

    // calibration
    Task task_ = kNone;
    int taskVowel_ = 0, taskHops_ = 0, taskLeft_ = 0;
    std::vector<std::array<float, kBands>> taskBands_;
    std::vector<float> taskA_, taskB_;
};

double sonarFrequency(double base, int tone); // Hz. The last (kTones) is the quiet place beside them

} // namespace breath
