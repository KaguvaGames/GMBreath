// Android: the player's permission, through GMBreathAndroid.java
#ifdef __ANDROID__
#include "br_host.h"

#include <jni.h>

JavaVM* gmbreathJavaVm(); // code_gen/android, put there by tools/patch_android_vm.py

namespace breath
{
namespace
{

std::mutex waitingMutex;
std::function<void(bool)> waiting;

struct Env
{
    JNIEnv* e = nullptr;
    bool attached = false;
    Env()
    {
        JavaVM* vm = gmbreathJavaVm();
        if (vm && vm->GetEnv(reinterpret_cast<void**>(&e), JNI_VERSION_1_6) != JNI_OK)
            attached = vm->AttachCurrentThread(&e, nullptr) == JNI_OK;
    }
    ~Env()
    {
        if (attached)
            gmbreathJavaVm()->DetachCurrentThread();
    }
};

jclass java = nullptr;

int call(const char* method)
{
    Env env;
    if (!env.e || !java)
        return 0;
    const jmethodID m = env.e->GetStaticMethodID(java, method, "()I");
    const int v = m ? env.e->CallStaticIntMethod(java, m) : 0;
    if (env.e->ExceptionCheck())
        env.e->ExceptionClear();
    return v;
}

} // namespace

int platformPermission() { return call("permission"); }
bool androidUnprocessed() { return call("unprocessed") == 1; }
void platformRequestPermission(std::function<void(bool)> done)
{
    {
        const std::lock_guard<std::mutex> lock(waitingMutex);
        waiting = std::move(done);
    }
    call("request");
}
void platformSession(bool) {}

} // namespace breath

extern "C" JNIEXPORT void JNICALL Java_com_gamemaker_GMBreath_GMBreathAndroid_nativeSetup(JNIEnv* env, jclass c)
{
    breath::java = static_cast<jclass>(env->NewGlobalRef(c));
}

extern "C" JNIEXPORT void JNICALL Java_com_gamemaker_GMBreath_GMBreathAndroid_nativePermission(JNIEnv*, jclass, jboolean granted)
{
    std::function<void(bool)> done;
    {
        const std::lock_guard<std::mutex> lock(breath::waitingMutex);
        done.swap(breath::waiting);
    }
    if (done)
        done(granted == JNI_TRUE);
}
#endif
