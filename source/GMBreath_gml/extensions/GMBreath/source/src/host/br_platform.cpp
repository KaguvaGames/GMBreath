// Windows and Linux: nobody is asked. (macOS and iOS: br_apple.mm, Android: br_android.cpp, HTML5: br_web.cpp)
#if !defined(__APPLE__) && !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)
#include "br_host.h"
namespace breath
{
int platformPermission() { return kGranted; }
void platformRequestPermission(std::function<void(bool)> done) { done(true); }
void platformSession(bool) {}
} // namespace breath
#endif
