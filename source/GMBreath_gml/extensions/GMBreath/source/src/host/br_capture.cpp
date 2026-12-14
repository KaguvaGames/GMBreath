// The microphone and the speakers with miniaudio: Windows, macOS, Linux, Android, iOS (there compiled through br_capture_apple.mm).
// Not HTML5. All of miniaudio is inside this file: the game, or GMMicrophone, may carry its own.
#if !defined(__EMSCRIPTEN__) && (!defined(__APPLE__) || defined(BR_APPLE))
#include "br_host.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
#define MA_API static
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_NODE_GRAPH
#define MA_NO_ENGINE
#define MA_NO_GENERATION
#define ma_ios_notification_handler gmbreath_ios_notification_handler // a class of Objective-C is seen by everybody
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>

#ifdef __ANDROID__
namespace breath { bool androidUnprocessed(); } // br_android.cpp
#endif

namespace breath
{
namespace
{

bool isVirtual(const char* name)
{
    std::string s(name);
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s.find("steam streaming") != std::string::npos || s.find("virtual") != std::string::npos || s.find("vb-audio") != std::string::npos;
}

#if defined(__linux__) && !defined(__ANDROID__)
// PulseAudio and PipeWire list what each output plays among the microphones. Its id ends in ".monitor"
bool isMonitorId(const char* id)
{
    const std::size_t n = id ? std::strlen(id) : 0;
    return n >= 8 && std::strcmp(id + n - 8, ".monitor") == 0;
}
bool isMonitor(const ma_context& c, const ma_device_info& i) { return c.backend == ma_backend_pulseaudio && isMonitorId(i.id.pulse); }
#else
bool isMonitor(const ma_context&, const ma_device_info&) { return false; }
#endif

class MiniaudioDevice final : public Device
{
public:
    ~MiniaudioDevice() override
    {
        close();
        if (contextOk_)
            ma_context_uninit(&context_);
    }

    std::vector<std::string> names() override
    {
        std::vector<std::string> out;
        for (const ma_device_info& i : list())
            out.emplace_back(i.name);
        return out;
    }

    std::string open(const std::string& name, bool speakersToo) override
    {
        close();
        const std::vector<ma_device_info> all = list();
        if (!contextOk_)
            return problem_;
        if (all.empty())
            return "no microphone";
        int index = -1;
        if (!name.empty())
        {
            for (std::size_t i = 0; i < all.size() && index < 0; ++i)
                if (name == all[i].name)
                    index = static_cast<int>(i);
            if (index < 0)
                return "no microphone called " + name;
        }
        for (std::size_t i = 0; i < all.size() && index < 0; ++i)
            if (all[i].isDefault && !isVirtual(all[i].name))
                index = static_cast<int>(i);
        for (std::size_t i = 0; i < all.size() && index < 0; ++i)
            if (!isVirtual(all[i].name))
                index = static_cast<int>(i);
        index = std::max(index, 0);
        const ma_device_info& chosen = all[static_cast<std::size_t>(index)];

        ma_device_config c = ma_device_config_init(ma_device_type_capture);
        c.capture.pDeviceID = chosen.isDefault ? nullptr : &chosen.id; // the default one: the system moves it when a headset comes
        c.capture.format = ma_format_f32;
        c.capture.channels = 1;
        c.sampleRate = 0; // its own: no conversion that could eat the highest tones
        c.periodSizeInMilliseconds = 10;
        c.performanceProfile = ma_performance_profile_low_latency;
        c.dataCallback = [](ma_device* d, void*, const void* in, ma_uint32 n) {
            if (in && !static_cast<MiniaudioDevice*>(d->pUserData)->closing_)
                Host::get().heard(static_cast<const float*>(in), n, static_cast<int>(d->sampleRate));
        };
        c.notificationCallback = noticed;
        c.pUserData = this;
#ifdef __ANDROID__
        // without the noise suppression and the automatic gain of a telephone call
        c.aaudio.inputPreset = androidUnprocessed() ? ma_aaudio_input_preset_unprocessed : ma_aaudio_input_preset_voice_recognition;
        c.opensl.recordingPreset = androidUnprocessed() ? ma_opensl_recording_preset_voice_unprocessed : ma_opensl_recording_preset_voice_recognition;
#endif
        closing_ = lost_ = false;
        ma_result r = ma_device_init(&context_, &c, &mic_);
        if (r != MA_SUCCESS)
            return std::string("the microphone does not open: ") + ma_result_description(r);
        micOk_ = true;
        r = ma_device_start(&mic_);
        if (r != MA_SUCCESS)
        {
            close();
            return std::string("the microphone does not start: ") + ma_result_description(r);
        }
        Host::get().opened(chosen.name, static_cast<int>(mic_.sampleRate), speakersToo && listen());
        return "";
    }

    void close() override
    {
        closing_ = true;
        tone(0, 0);
        if (toneOk_)
            ma_device_uninit(&tone_);
        if (speakersOk_)
            ma_device_uninit(&speakers_);
        if (micOk_)
            ma_device_uninit(&mic_);
        toneOk_ = speakersOk_ = micOk_ = false;
        lost_ = false;
    }

    void tone(double volume, double frequency) override
    {
        toneWant_ = 0;
        if (toneOk_ && (volume <= 0 || frequency != toneF_))
        {
            ma_sleep(30); // it fades out first: a tone that stops at once is a click
            ma_device_uninit(&tone_);
            toneOk_ = false;
        }
        if (volume <= 0 || closing_)
            return;
        if (!toneOk_)
        {
            toneF_ = frequency;
            toneNow_ = 0;
            phase_.fill(0);
            ma_device_config c = ma_device_config_init(ma_device_type_playback);
            c.playback.format = ma_format_f32;
            c.playback.channels = 0;
            c.sampleRate = 0;
            c.dataCallback = [](ma_device* d, void* out, const void*, ma_uint32 n) { static_cast<MiniaudioDevice*>(d->pUserData)->play(static_cast<float*>(out), n, d->playback.channels, d->sampleRate); };
            c.pUserData = this;
            if (ma_device_init(&context_, &c, &tone_) != MA_SUCCESS)
                return;
            toneOk_ = true;
            if (ma_device_start(&tone_) != MA_SUCCESS)
            {
                ma_device_uninit(&tone_);
                toneOk_ = false;
                return;
            }
        }
        toneWant_ = static_cast<float>(std::min(volume, optionClamp(kSonarVolume, 1)));
    }

    bool lost() override { return lost_.exchange(false); }

private:
    const std::vector<ma_device_info>& list()
    {
        list_.clear();
        if (!contextOk_)
        {
            ma_context_config c = ma_context_config_init();
            // iOS: br_apple.mm sets up the audio session, so that the game's own sound goes on
            c.coreaudio.sessionCategory = ma_ios_session_category_none;
            c.coreaudio.noAudioSessionActivate = c.coreaudio.noAudioSessionDeactivate = MA_TRUE;
            c.pulse.pApplicationName = "GameMaker";
            const ma_result r = ma_context_init(nullptr, 0, &c, &context_);
            if (r != MA_SUCCESS)
            {
                problem_ = std::string("no audio system: ") + ma_result_description(r);
                return list_;
            }
            contextOk_ = true;
        }
        ma_device_info *play = nullptr, *in = nullptr;
        ma_uint32 plays = 0, ins = 0;
        if (ma_context_get_devices(&context_, &play, &plays, &in, &ins) == MA_SUCCESS)
            for (ma_uint32 i = 0; i < ins && i < 64; ++i)
                if (!isMonitor(context_, in[i]))
                    list_.push_back(in[i]);
        return list_;
    }

    // What the speakers play
    bool listen()
    {
#if defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__))
        ma_device_config c = ma_device_config_init(ma_device_type_capture);
#endif
#if defined(_WIN32)
        c.deviceType = ma_device_type_loopback;
#elif defined(__linux__) && !defined(__ANDROID__)
        if (context_.backend != ma_backend_pulseaudio)
            return false;
        ma_device_id id{};
        std::strncpy(id.pulse, "@DEFAULT_MONITOR@", sizeof id.pulse - 1);
        c.capture.pDeviceID = &id;
#else
        return false;
#endif
#if defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__))
        c.capture.format = ma_format_f32;
        c.capture.channels = 1;
        c.sampleRate = 0;
        c.periodSizeInMilliseconds = 10;
        c.dataCallback = [](ma_device* d, void*, const void* in, ma_uint32 n) {
            if (in && !static_cast<MiniaudioDevice*>(d->pUserData)->closing_)
                Host::get().played(static_cast<const float*>(in), n, static_cast<int>(d->sampleRate));
        };
        c.pUserData = this;
        if (ma_device_init(&context_, &c, &speakers_) != MA_SUCCESS)
            return false;
        speakersOk_ = true;
        if (ma_device_start(&speakers_) == MA_SUCCESS)
            return true;
        ma_device_uninit(&speakers_);
        speakersOk_ = false;
        return false;
#endif
    }

    static void noticed(const ma_device_notification* n)
    {
        MiniaudioDevice* self = static_cast<MiniaudioDevice*>(n->pDevice->pUserData);
        if (self->closing_)
            return;
        if (n->type == ma_device_notification_type_stopped || n->type == ma_device_notification_type_interruption_ended)
            self->lost_ = true;
#if defined(__linux__) && !defined(__ANDROID__)
        // The microphone was unplugged and PulseAudio went on with what the speakers play: look for another one
        if (n->type == ma_device_notification_type_rerouted && n->pDevice->pContext->backend == ma_backend_pulseaudio && n->pDevice->pulse.pStreamCapture && n->pDevice->pContext->pulse.pa_stream_get_device_name)
        {
            using Name = const char* (*)(void*);
            if (isMonitorId(reinterpret_cast<Name>(n->pDevice->pContext->pulse.pa_stream_get_device_name)(n->pDevice->pulse.pStreamCapture)))
                self->lost_ = true;
        }
#endif
    }

    void play(float* out, ma_uint32 n, ma_uint32 channels, ma_uint32 rate)
    {
        const float want = toneWant_;
        const float step = 0.3f / (0.02f * static_cast<float>(rate)); // 20 ms from nothing to the loudest
        for (ma_uint32 i = 0; i < n; ++i)
        {
            toneNow_ += std::min(step, std::max(-step, want - toneNow_));
            double v = 0;
            for (std::size_t k = 0; k < kTones; ++k)
            {
                const double f = sonarFrequency(toneF_, static_cast<int>(k));
                if (f < rate * 0.48)
                    v += std::sin(phase_[k]);
                phase_[k] = std::fmod(phase_[k] + 2 * kPi * f / rate, 2 * kPi);
            }
            for (ma_uint32 c = 0; c < channels; ++c)
                out[i * channels + c] = c < 2 ? static_cast<float>(v / kTones) * toneNow_ : 0; // not from five places at once
        }
    }

    ma_context context_{};
    ma_device mic_{}, speakers_{}, tone_{};
    bool contextOk_ = false, micOk_ = false, speakersOk_ = false, toneOk_ = false;
    std::atomic<bool> closing_{true}, lost_{false};
    std::atomic<float> toneWant_{0};
    float toneNow_ = 0;
    double toneF_ = 0;
    std::array<double, kTones> phase_{};
    std::vector<ma_device_info> list_;
    std::string problem_;
};

} // namespace

std::unique_ptr<Device> makeDevice() { return std::make_unique<MiniaudioDevice>(); }

} // namespace breath
#endif
