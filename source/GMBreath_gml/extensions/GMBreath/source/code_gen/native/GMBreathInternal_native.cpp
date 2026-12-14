// ##### extgen :: Auto-generated file do not edit!! #####

#include "GMBreathInternal_native.h"
#include "GMBreathInternal_exports.h"

using namespace gm_structs;
using namespace gm::wire::codec;

static gm::runtime::DispatchQueue __dispatch_queue;

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMBreath_invocation_handler(char* __ret_buffer, double __ret_buffer_length)
{
    gm::byteio::BufferWriter __bw{ __ret_buffer, static_cast<size_t>(__ret_buffer_length) };
    return __dispatch_queue.fetch(__bw);
}

static std::queue<gm::wire::GMBuffer> __buffer_queue;

// Internal function used for queueing buffers to native code
GMEXPORT double __EXT_NATIVE__GMBreath_queue_buffer(char* __arg_buffer, double __arg_buffer_length)
{
    gm::wire::GMBuffer __buff{__arg_buffer, static_cast<uint64_t>(__arg_buffer_length)};
    __buffer_queue.push(__buff);

    return 1.0;
}

GMEXPORT char* __EXT_NATIVE__breath_get_version()
{
    static std::string __result;
    __result = breath_get_version();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__breath_permission()
{
    auto&& __result = breath_permission();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_request_permission(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = breath_request_permission(callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_start(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: options, type: optional<struct BreathOptions>
    std::optional<gm_structs::BreathOptions> options = gm::wire::codec::readOptional<gm_structs::BreathOptions>(__br);

    // field: callback, type: optional<Function>
    std::optional<gm::wire::GMFunction> callback = std::nullopt;
    if (gm::wire::codec::readValue<bool>(__br))
    {
        callback = gm::wire::codec::readFunction(__br, &__dispatch_queue);
    }

    auto&& __result = breath_start(options, callback);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_stop()
{
    auto&& __result = breath_stop();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_is_running()
{
    auto&& __result = breath_is_running();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_shutdown()
{
    breath_shutdown();
    return 0;
}

GMEXPORT char* __EXT_NATIVE__breath_last_error()
{
    static std::string __result;
    __result = breath_last_error();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__breath_device_count()
{
    auto&& __result = breath_device_count();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__breath_device_name(double index)
{
    static std::string __result;
    __result = breath_device_name(static_cast<std::int32_t>(index));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__breath_enable(double detector, double on)
{
    auto&& __result = breath_enable(static_cast<std::int32_t>(detector), static_cast<bool>(on));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_is_enabled(double detector)
{
    auto&& __result = breath_is_enabled(static_cast<std::int32_t>(detector));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_set_option(double option, double value)
{
    auto&& __result = breath_set_option(static_cast<std::int32_t>(option), static_cast<double>(value));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_get_option(double option)
{
    auto&& __result = breath_get_option(static_cast<std::int32_t>(option));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_axis(double axis)
{
    auto&& __result = breath_axis(static_cast<std::int32_t>(axis));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_get_blow(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = breath_get_blow();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct BreathBlow
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__breath_get_claps(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = breath_get_claps();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct BreathClaps
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__breath_get_voice(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = breath_get_voice();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct BreathVoice
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__breath_get_hand(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = breath_get_hand();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct BreathHand
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__breath_get_info(char* __ret_buffer, double __ret_buffer_length)
{
    auto&& __result = breath_get_info();
    gm::byteio::BufferWriter __bw{__ret_buffer, static_cast<size_t>(__ret_buffer_length)};

    // return: __result, type: struct BreathInfo
    gm::wire::codec::writeValue(__bw, __result);
    return 0;
}

GMEXPORT double __EXT_NATIVE__breath_calibrate(double seconds)
{
    auto&& __result = breath_calibrate(static_cast<double>(seconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_calibrate_vowel(double vowel, double seconds)
{
    auto&& __result = breath_calibrate_vowel(static_cast<std::int32_t>(vowel), static_cast<double>(seconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_calibrate_blow(double seconds)
{
    auto&& __result = breath_calibrate_blow(static_cast<double>(seconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_calibrate_cancel()
{
    auto&& __result = breath_calibrate_cancel();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__breath_calibration_save()
{
    static std::string __result;
    __result = breath_calibration_save();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__breath_calibration_load(char* text)
{
    auto&& __result = breath_calibration_load(text);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_calibration_reset()
{
    auto&& __result = breath_calibration_reset();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_ignore(double seconds)
{
    auto&& __result = breath_ignore(static_cast<double>(seconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_clap_pattern_add(char* name, char* pattern)
{
    auto&& __result = breath_clap_pattern_add(name, pattern);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_clap_pattern_remove(char* name)
{
    auto&& __result = breath_clap_pattern_remove(name);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_clap_pattern_clear()
{
    auto&& __result = breath_clap_pattern_clear();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_feed(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: samples, type: Buffer
    gm::wire::GMBuffer samples = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: Int32
    std::int32_t offset = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: count, type: Int32
    std::int32_t count = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: rate, type: Int32
    std::int32_t rate = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: format, type: Int32
    std::int32_t format = gm::wire::codec::readValue<std::int32_t>(__br);

    auto&& __result = breath_feed(samples, offset, count, rate, format);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_feed_reference(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: samples, type: Buffer
    gm::wire::GMBuffer samples = __buffer_queue.front();
    __buffer_queue.pop();

    // field: offset, type: Int32
    std::int32_t offset = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: count, type: Int32
    std::int32_t count = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: rate, type: Int32
    std::int32_t rate = gm::wire::codec::readValue<std::int32_t>(__br);

    // field: format, type: Int32
    std::int32_t format = gm::wire::codec::readValue<std::int32_t>(__br);

    auto&& __result = breath_feed_reference(samples, offset, count, rate, format);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_simulate(char* __arg_buffer, double __arg_buffer_length)
{
    gm::byteio::BufferReader __br{__arg_buffer, static_cast<size_t>(__arg_buffer_length)};

    // field: sound, type: struct BreathSimulated
    gm_structs::BreathSimulated sound = gm::wire::codec::readValue<gm_structs::BreathSimulated>(__br);

    auto&& __result = breath_simulate(sound);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_simulate_room(double noise, double sonar)
{
    auto&& __result = breath_simulate_room(static_cast<double>(noise), static_cast<bool>(sonar));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_simulate_run(double seconds)
{
    auto&& __result = breath_simulate_run(static_cast<double>(seconds));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__breath_pending()
{
    auto&& __result = breath_pending();
    return static_cast<double>(__result);
}

