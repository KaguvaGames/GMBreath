// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include <cstdint>
#include <string_view>
#include <vector>
#include <array>
#include <optional>
#include "core/GMExtWire.h"

namespace gm_consts
{
}


namespace gm_enums
{
    enum class BreathError : std::int32_t
    {
        Ok = 0,
        NotRunning = -1,
        NoPermission = -2,
        NoMicrophone = -3,
        InvalidArgument = -4,
        Busy = -5,
        Unsupported = -6,
        Failed = -7
    };

    enum class BreathDetector : std::int32_t
    {
        Blow = 0,
        Clap = 1,
        Voice = 2,
        Sonar = 3
    };

    enum class BreathEventType : std::int32_t
    {
        Started = 0,
        Stopped = 1,
        Failed = 2,
        Calibrated = 3,
        BlowStart = 4,
        BlowEnd = 5,
        Clap = 6,
        ClapsEnd = 7,
        ClapPattern = 8,
        VoiceStart = 9,
        VoiceEnd = 10,
        Vowel = 11,
        SonarReady = 12,
        SonarUnavailable = 13,
        HandNear = 14,
        HandAway = 15
    };

    enum class BreathVowel : std::int32_t
    {
        None = -1,
        A = 0,
        E = 1,
        I = 2,
        O = 3,
        U = 4
    };

    enum class BreathAxis : std::int32_t
    {
        Blow = 0,
        Loudness = 1,
        Pitch = 2,
        VowelX = 3,
        VowelY = 4,
        Hand = 5,
        HandSpeed = 6,
        Level = 7
    };

    enum class BreathCalibration : std::int32_t
    {
        Room = 1,
        Vowel = 2,
        Blow = 3
    };

    enum class BreathOption : std::int32_t
    {
        SensitivityBlow = 0,
        SensitivityClap = 1,
        SensitivityVoice = 2,
        SensitivitySonar = 3,
        BlowMinTime = 4,
        BlowFull = 5,
        ClapGap = 6,
        VoiceMinTime = 7,
        VowelHold = 8,
        PitchCenter = 9,
        PitchRange = 10,
        Smoothing = 11,
        SonarVolume = 12,
        SonarFrequency = 13,
        SonarRange = 14,
        InputGain = 15
    };

    enum class BreathPermission : std::int32_t
    {
        Unknown = 0,
        Granted = 1,
        Denied = 2
    };

    enum class BreathSource : std::int32_t
    {
        Microphone = 0,
        Feed = 1,
        Simulation = 2
    };

    enum class BreathFormat : std::int32_t
    {
        Int16 = 0,
        Float32 = 1
    };

    enum class BreathSound : std::int32_t
    {
        Quiet = 0,
        Blow = 1,
        Clap = 2,
        Sing = 3,
        Talk = 4,
        Wind = 5,
        Music = 6,
        Shh = 7,
        Knock = 8,
        Click = 9,
        Fan = 10,
        Applause = 11,
        HandNear = 12,
        HandAway = 13
    };

}


namespace gm_structs
{
    struct BreathOptions;
    struct BreathEvent;
    struct BreathBlow;
    struct BreathClaps;
    struct BreathVoice;
    struct BreathHand;
    struct BreathInfo;
    struct BreathSimulated;

    struct BreathOptions
    {
        std::optional<bool> blow;
        std::optional<bool> claps;
        std::optional<bool> voice;
        std::optional<bool> sonar;
        std::optional<gm_enums::BreathSource> source;
        std::optional<std::string> device;
        std::optional<bool> game_sound;
    };

    struct BreathEvent
    {
        gm_enums::BreathEventType type;
        double value;
        double duration;
        std::int32_t count;
        std::int32_t vowel;
        std::string name;
        double time;
        double age;
    };

    struct BreathBlow
    {
        bool active;
        double strength;
        double time;
        double wind;
    };

    struct BreathClaps
    {
        std::int32_t count;
        std::int32_t total;
        double strength;
        double tempo;
        double since;
    };

    struct BreathVoice
    {
        bool active;
        double pitch;
        double note;
        double pitch_axis;
        double loudness;
        std::int32_t vowel;
        double sure;
        bool steady;
        double x;
        double y;
        double time;
        double a;
        double e;
        double i;
        double o;
        double u;
    };

    struct BreathHand
    {
        bool ready;
        bool unavailable;
        bool moving;
        double speed;
        double travel;
        double position;
        double signal;
    };

    struct BreathInfo
    {
        bool running;
        std::int32_t source;
        std::string device;
        std::int32_t rate;
        double time;
        double level;
        double noise;
        double echo;
        bool game_sound;
        bool clipping;
        bool ready;
        bool ignoring;
        bool calibrating;
        double load;
        std::int32_t lost;
    };

    struct BreathSimulated
    {
        gm_enums::BreathSound sound;
        std::optional<double> seconds;
        std::optional<double> strength;
        std::optional<double> pitch;
        std::optional<gm_enums::BreathVowel> vowel;
        std::optional<double> mouth;
        std::optional<bool> speakers;
    };

}

namespace gm::wire::codec
{
    template<>
    inline void writeValue<gm_structs::BreathOptions>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathOptions& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.blow);
        gm::wire::codec::writeValue(_buf, obj.claps);
        gm::wire::codec::writeValue(_buf, obj.voice);
        gm::wire::codec::writeValue(_buf, obj.sonar);
        gm::wire::codec::writeValue(_buf, obj.source);
        gm::wire::codec::writeValue(_buf, obj.device);
        gm::wire::codec::writeValue(_buf, obj.game_sound);
    }

    template<>
    inline gm_structs::BreathOptions readValue<gm_structs::BreathOptions>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathOptions obj;
        obj.blow = gm::wire::codec::readOptional<bool>(_buf);
        obj.claps = gm::wire::codec::readOptional<bool>(_buf);
        obj.voice = gm::wire::codec::readOptional<bool>(_buf);
        obj.sonar = gm::wire::codec::readOptional<bool>(_buf);
        obj.source = gm::wire::codec::readOptional<gm_enums::BreathSource>(_buf);
        obj.device = gm::wire::codec::readOptional<std::string>(_buf);
        obj.game_sound = gm::wire::codec::readOptional<bool>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathEvent>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathEvent& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.type);
        gm::wire::codec::writeValue(_buf, obj.value);
        gm::wire::codec::writeValue(_buf, obj.duration);
        gm::wire::codec::writeValue(_buf, obj.count);
        gm::wire::codec::writeValue(_buf, obj.vowel);
        gm::wire::codec::writeValue(_buf, obj.name);
        gm::wire::codec::writeValue(_buf, obj.time);
        gm::wire::codec::writeValue(_buf, obj.age);
    }

    template<>
    inline gm_structs::BreathEvent readValue<gm_structs::BreathEvent>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathEvent obj;
        obj.type = gm::wire::codec::readValue<gm_enums::BreathEventType>(_buf);
        obj.value = gm::wire::codec::readValue<double>(_buf);
        obj.duration = gm::wire::codec::readValue<double>(_buf);
        obj.count = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.vowel = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.name = gm::wire::codec::readValue<std::string>(_buf);
        obj.time = gm::wire::codec::readValue<double>(_buf);
        obj.age = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathBlow>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathBlow& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.active);
        gm::wire::codec::writeValue(_buf, obj.strength);
        gm::wire::codec::writeValue(_buf, obj.time);
        gm::wire::codec::writeValue(_buf, obj.wind);
    }

    template<>
    inline gm_structs::BreathBlow readValue<gm_structs::BreathBlow>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathBlow obj;
        obj.active = gm::wire::codec::readValue<bool>(_buf);
        obj.strength = gm::wire::codec::readValue<double>(_buf);
        obj.time = gm::wire::codec::readValue<double>(_buf);
        obj.wind = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathClaps>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathClaps& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.count);
        gm::wire::codec::writeValue(_buf, obj.total);
        gm::wire::codec::writeValue(_buf, obj.strength);
        gm::wire::codec::writeValue(_buf, obj.tempo);
        gm::wire::codec::writeValue(_buf, obj.since);
    }

    template<>
    inline gm_structs::BreathClaps readValue<gm_structs::BreathClaps>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathClaps obj;
        obj.count = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.total = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.strength = gm::wire::codec::readValue<double>(_buf);
        obj.tempo = gm::wire::codec::readValue<double>(_buf);
        obj.since = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathVoice>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathVoice& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.active);
        gm::wire::codec::writeValue(_buf, obj.pitch);
        gm::wire::codec::writeValue(_buf, obj.note);
        gm::wire::codec::writeValue(_buf, obj.pitch_axis);
        gm::wire::codec::writeValue(_buf, obj.loudness);
        gm::wire::codec::writeValue(_buf, obj.vowel);
        gm::wire::codec::writeValue(_buf, obj.sure);
        gm::wire::codec::writeValue(_buf, obj.steady);
        gm::wire::codec::writeValue(_buf, obj.x);
        gm::wire::codec::writeValue(_buf, obj.y);
        gm::wire::codec::writeValue(_buf, obj.time);
        gm::wire::codec::writeValue(_buf, obj.a);
        gm::wire::codec::writeValue(_buf, obj.e);
        gm::wire::codec::writeValue(_buf, obj.i);
        gm::wire::codec::writeValue(_buf, obj.o);
        gm::wire::codec::writeValue(_buf, obj.u);
    }

    template<>
    inline gm_structs::BreathVoice readValue<gm_structs::BreathVoice>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathVoice obj;
        obj.active = gm::wire::codec::readValue<bool>(_buf);
        obj.pitch = gm::wire::codec::readValue<double>(_buf);
        obj.note = gm::wire::codec::readValue<double>(_buf);
        obj.pitch_axis = gm::wire::codec::readValue<double>(_buf);
        obj.loudness = gm::wire::codec::readValue<double>(_buf);
        obj.vowel = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.sure = gm::wire::codec::readValue<double>(_buf);
        obj.steady = gm::wire::codec::readValue<bool>(_buf);
        obj.x = gm::wire::codec::readValue<double>(_buf);
        obj.y = gm::wire::codec::readValue<double>(_buf);
        obj.time = gm::wire::codec::readValue<double>(_buf);
        obj.a = gm::wire::codec::readValue<double>(_buf);
        obj.e = gm::wire::codec::readValue<double>(_buf);
        obj.i = gm::wire::codec::readValue<double>(_buf);
        obj.o = gm::wire::codec::readValue<double>(_buf);
        obj.u = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathHand>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathHand& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.ready);
        gm::wire::codec::writeValue(_buf, obj.unavailable);
        gm::wire::codec::writeValue(_buf, obj.moving);
        gm::wire::codec::writeValue(_buf, obj.speed);
        gm::wire::codec::writeValue(_buf, obj.travel);
        gm::wire::codec::writeValue(_buf, obj.position);
        gm::wire::codec::writeValue(_buf, obj.signal);
    }

    template<>
    inline gm_structs::BreathHand readValue<gm_structs::BreathHand>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathHand obj;
        obj.ready = gm::wire::codec::readValue<bool>(_buf);
        obj.unavailable = gm::wire::codec::readValue<bool>(_buf);
        obj.moving = gm::wire::codec::readValue<bool>(_buf);
        obj.speed = gm::wire::codec::readValue<double>(_buf);
        obj.travel = gm::wire::codec::readValue<double>(_buf);
        obj.position = gm::wire::codec::readValue<double>(_buf);
        obj.signal = gm::wire::codec::readValue<double>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathInfo>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathInfo& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.running);
        gm::wire::codec::writeValue(_buf, obj.source);
        gm::wire::codec::writeValue(_buf, obj.device);
        gm::wire::codec::writeValue(_buf, obj.rate);
        gm::wire::codec::writeValue(_buf, obj.time);
        gm::wire::codec::writeValue(_buf, obj.level);
        gm::wire::codec::writeValue(_buf, obj.noise);
        gm::wire::codec::writeValue(_buf, obj.echo);
        gm::wire::codec::writeValue(_buf, obj.game_sound);
        gm::wire::codec::writeValue(_buf, obj.clipping);
        gm::wire::codec::writeValue(_buf, obj.ready);
        gm::wire::codec::writeValue(_buf, obj.ignoring);
        gm::wire::codec::writeValue(_buf, obj.calibrating);
        gm::wire::codec::writeValue(_buf, obj.load);
        gm::wire::codec::writeValue(_buf, obj.lost);
    }

    template<>
    inline gm_structs::BreathInfo readValue<gm_structs::BreathInfo>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathInfo obj;
        obj.running = gm::wire::codec::readValue<bool>(_buf);
        obj.source = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.device = gm::wire::codec::readValue<std::string>(_buf);
        obj.rate = gm::wire::codec::readValue<std::int32_t>(_buf);
        obj.time = gm::wire::codec::readValue<double>(_buf);
        obj.level = gm::wire::codec::readValue<double>(_buf);
        obj.noise = gm::wire::codec::readValue<double>(_buf);
        obj.echo = gm::wire::codec::readValue<double>(_buf);
        obj.game_sound = gm::wire::codec::readValue<bool>(_buf);
        obj.clipping = gm::wire::codec::readValue<bool>(_buf);
        obj.ready = gm::wire::codec::readValue<bool>(_buf);
        obj.ignoring = gm::wire::codec::readValue<bool>(_buf);
        obj.calibrating = gm::wire::codec::readValue<bool>(_buf);
        obj.load = gm::wire::codec::readValue<double>(_buf);
        obj.lost = gm::wire::codec::readValue<std::int32_t>(_buf);
        return obj;
    }

    template<>
    inline void writeValue<gm_structs::BreathSimulated>(gm::byteio::IByteWriter& _buf, const gm_structs::BreathSimulated& obj)
    {
        gm::wire::codec::writeValue(_buf, obj.sound);
        gm::wire::codec::writeValue(_buf, obj.seconds);
        gm::wire::codec::writeValue(_buf, obj.strength);
        gm::wire::codec::writeValue(_buf, obj.pitch);
        gm::wire::codec::writeValue(_buf, obj.vowel);
        gm::wire::codec::writeValue(_buf, obj.mouth);
        gm::wire::codec::writeValue(_buf, obj.speakers);
    }

    template<>
    inline gm_structs::BreathSimulated readValue<gm_structs::BreathSimulated>(gm::byteio::BufferReader& _buf)
    {
        gm_structs::BreathSimulated obj;
        obj.sound = gm::wire::codec::readValue<gm_enums::BreathSound>(_buf);
        obj.seconds = gm::wire::codec::readOptional<double>(_buf);
        obj.strength = gm::wire::codec::readOptional<double>(_buf);
        obj.pitch = gm::wire::codec::readOptional<double>(_buf);
        obj.vowel = gm::wire::codec::readOptional<gm_enums::BreathVowel>(_buf);
        obj.mouth = gm::wire::codec::readOptional<double>(_buf);
        obj.speakers = gm::wire::codec::readOptional<bool>(_buf);
        return obj;
    }

}

namespace gm::wire::details
{
    template<>
    struct gm_struct_traits<gm_structs::BreathOptions>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 0;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathEvent>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 1;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathBlow>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 2;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathClaps>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 3;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathVoice>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 4;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathHand>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 5;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathInfo>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 6;
    };

    template<>
    struct gm_struct_traits<gm_structs::BreathSimulated>
    {
        static constexpr bool is_gm_struct = true;
        static constexpr std::uint32_t codec_id = 7;
    };

}

std::string breath_get_version();
std::int32_t breath_permission();
std::int32_t breath_request_permission(const std::optional<gm::wire::GMFunction>& callback);
std::int32_t breath_start(const std::optional<gm_structs::BreathOptions>& options, const std::optional<gm::wire::GMFunction>& callback);
std::int32_t breath_stop();
bool breath_is_running();
void breath_shutdown();
std::string breath_last_error();
std::int32_t breath_device_count();
std::string breath_device_name(std::int32_t index);
std::int32_t breath_enable(std::int32_t detector, bool on);
bool breath_is_enabled(std::int32_t detector);
std::int32_t breath_set_option(std::int32_t option, double value);
double breath_get_option(std::int32_t option);
double breath_axis(std::int32_t axis);
gm_structs::BreathBlow breath_get_blow();
gm_structs::BreathClaps breath_get_claps();
gm_structs::BreathVoice breath_get_voice();
gm_structs::BreathHand breath_get_hand();
gm_structs::BreathInfo breath_get_info();
std::int32_t breath_calibrate(double seconds);
std::int32_t breath_calibrate_vowel(std::int32_t vowel, double seconds);
std::int32_t breath_calibrate_blow(double seconds);
std::int32_t breath_calibrate_cancel();
std::string breath_calibration_save();
std::int32_t breath_calibration_load(std::string_view text);
std::int32_t breath_calibration_reset();
std::int32_t breath_ignore(double seconds);
std::int32_t breath_clap_pattern_add(std::string_view name, std::string_view pattern);
bool breath_clap_pattern_remove(std::string_view name);
std::int32_t breath_clap_pattern_clear();
std::int32_t breath_feed(gm::wire::GMBuffer samples, std::int32_t offset, std::int32_t count, std::int32_t rate, std::int32_t format);
std::int32_t breath_feed_reference(gm::wire::GMBuffer samples, std::int32_t offset, std::int32_t count, std::int32_t rate, std::int32_t format);
std::int32_t breath_simulate(const gm_structs::BreathSimulated& sound);
std::int32_t breath_simulate_room(double noise, bool sonar);
std::int32_t breath_simulate_run(double seconds);
double breath_pending();
