// Between the recogniser (src/core) and the game: where the sound comes from, the thread, and what is learnt about the player
#pragma once
#include "br_air.h"
#include "br_engine.h"
#include "br_resample.h"

#include <atomic>
#include <condition_variable>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace breath
{

enum Error { kOk = 0, kNotRunning = -1, kNoPermission = -2, kNoMicrophone = -3, kInvalidArgument = -4, kBusy = -5, kUnsupported = -6, kFailedError = -7 };
enum Permission { kUnknown = 0, kGranted = 1, kDenied = 2 };
enum Source { kMicrophone = 0, kFeed = 1, kSimulation = 2 };

// A platform's microphone and speakers (br_capture.cpp with miniaudio; on the web the page's own, br_web.cpp)
class Device
{
public:
    virtual ~Device() = default;
    // Blocks on native platforms. "" = it runs (or, on the web, will: Host::opened follows), else what went wrong
    virtual std::string open(const std::string& name, bool speakersToo) = 0;
    virtual void close() = 0;
    virtual void tone(double volume, double frequency) = 0; // 0 = off
    virtual bool lost() = 0; // it stopped by itself since the last call
    virtual std::vector<std::string> names() = 0;
};
std::unique_ptr<Device> makeDevice();
int platformPermission();
void platformRequestPermission(std::function<void(bool)> done); // done may come on any thread, once
void platformSession(bool on); // iOS: recording and playing at the same time

class Host
{
public:
    static Host& get();
    struct Settings { int source = kMicrophone; std::string device; bool gameSound = true; };

    int start(const Settings& s, std::function<void(const Event&)> listener);
    int stop();
    void shutdown();
    bool running();
    bool active(); // started, also while the microphone opens
    std::string error();
    int fail(int code, const std::string& why);
    int ok() { return fail(kOk, ""); }
    std::vector<std::string> devices(bool refresh);

    // The engine, with nobody else in it
    template <class F> auto with(F&& f)
    {
        const std::lock_guard<std::mutex> lock(engineMutex_);
        return f(engine_);
    }
    struct Info { bool running = false, gameSound = false, calibrating = false; int source = 0, rate = 0, lost = 0; std::string device; double load = 0; };
    Info info();
    std::string saveCalibration();
    bool loadCalibration(const std::string& text);

    int feed(const float* x, std::size_t n, int rate, bool reference);
    int simulate(const Made& m);
    int room(double noise, bool sonar);
    int run(double seconds);
    double pending();

    // From the device, on any thread
    void heard(const float* x, std::size_t n, int rate);
    void played(const float* x, std::size_t n, int rate);
    void opened(const std::string& name, int rate, bool speakersToo);
    void refused(const std::string& why);

    void tick(); // one turn of the worker. On the web the page calls it each frame
    ~Host();

private:
    Host() = default;
    void work();
    void wake();
    void hop(const float* mic, const float* reference);
    void tell();
    void say(int type, const std::string& name, double value = 0);
    void openNow();
    void closeNow();

    std::mutex mutex_;       // what follows up to the engine
    std::condition_variable wake_;
    std::thread worker_;
    bool quit_ = false, want_ = false, running_ = false, opening_ = false, asking_ = false, retry_ = false;
    int generation_ = 0, tries_ = 0;
    double retryAt_ = 0;
    Settings settings_;
    std::string error_, deviceName_;
    int rate_ = 0;
    bool speakersToo_ = false;
    std::vector<std::string> names_;

    std::mutex engineMutex_; // the engine and the made-up room
    Engine engine_;
    Air air_;
    bool simulatedSonar_ = true, stepped_ = false;
    double simulatedRoom_ = -70, clock_ = 0, load_ = 0;

    std::mutex ringMutex_;   // sound that waits
    Resampler micIn_, refIn_;
    std::vector<float> mic_, ref_;
    std::size_t micAt_ = 0, refAt_ = 0;
    int lost_ = 0;
    long long refSeen_ = 0;
    bool alive_ = false;     // the microphone gave something other than zeros since it opened
    double zeros_ = 0;       // seconds of nothing but zeros before that
    int reopened_ = 0;

    std::mutex tellMutex_;   // events go out one after the other
    std::function<void(const Event&)> listener_;
    std::vector<Event> extra_;

    std::mutex deviceMutex_;
    std::unique_ptr<Device> device_;
    double toneVolume_ = 0, toneFrequency_ = 0;
};

} // namespace breath
