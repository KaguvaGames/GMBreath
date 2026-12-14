// HTML5: the page opens the microphone and plays the tones (tools/web/bridge.js); this side says what it wants and takes the samples
#ifdef __EMSCRIPTEN__
#include "br_host.h"

#include <emscripten.h>

namespace breath
{
namespace
{

struct Wants { bool mic = false, echoCancel = true; double volume = 0, frequency = 0; std::string device; int turn = 0; } wants;
int permission = kUnknown;
bool asking = false, gone = false;
std::function<void(bool)> waiting;
std::vector<std::string> list;

class PageDevice final : public Device
{
public:
    std::string open(const std::string& name, bool speakersToo) override
    {
        wants.mic = true;
        wants.device = name;
        wants.echoCancel = speakersToo;
        ++wants.turn;
        return "";
    }
    void close() override { wants.mic = false; }
    void tone(double volume, double frequency) override
    {
        wants.volume = volume;
        wants.frequency = frequency;
    }
    bool lost() override
    {
        const bool was = gone;
        gone = false;
        return was;
    }
    std::vector<std::string> names() override { return list; }
};

} // namespace

std::unique_ptr<Device> makeDevice() { return std::make_unique<PageDevice>(); }
int platformPermission() { return permission; }
void platformRequestPermission(std::function<void(bool)> done)
{
    waiting = std::move(done);
    asking = true;
}
void platformSession(bool) {}

} // namespace breath

using namespace breath;
extern "C"
{
EMSCRIPTEN_KEEPALIVE int br_web_asks() { return asking; }
EMSCRIPTEN_KEEPALIVE int br_web_mic() { return wants.mic ? wants.turn : 0; }
EMSCRIPTEN_KEEPALIVE const char* br_web_device() { return wants.device.c_str(); }
EMSCRIPTEN_KEEPALIVE int br_web_echo_cancel() { return wants.echoCancel && !Host::get().with([](Engine& e) { return e.enabled(kSonar); }); }
EMSCRIPTEN_KEEPALIVE double br_web_volume() { return wants.mic ? wants.volume : 0; }
EMSCRIPTEN_KEEPALIVE double br_web_frequency() { return wants.frequency; }
EMSCRIPTEN_KEEPALIVE void br_web_permission(int state)
{
    permission = state;
    if (!asking || state == kUnknown)
        return;
    asking = false;
    std::function<void(bool)> done;
    done.swap(waiting);
    if (done)
        done(state == kGranted);
}
EMSCRIPTEN_KEEPALIVE void br_web_names_clear() { list.clear(); }
EMSCRIPTEN_KEEPALIVE void br_web_name(const char* name) { list.emplace_back(name); }
EMSCRIPTEN_KEEPALIVE void br_web_opened(const char* name, int rate, int cancels) { Host::get().opened(name, rate, cancels != 0); }
EMSCRIPTEN_KEEPALIVE void br_web_refused(const char* why) { Host::get().refused(why); }
EMSCRIPTEN_KEEPALIVE void br_web_lost() { gone = true; }
EMSCRIPTEN_KEEPALIVE void br_web_heard(const float* x, int n, int rate) { Host::get().heard(x, static_cast<std::size_t>(n), rate); }
EMSCRIPTEN_KEEPALIVE void br_web_tick() { Host::get().tick(); }
}
#endif
