// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include "core/GMExtUtils.h"

// Internal function used for fetching dispatched function calls to GML
GMEXPORT double __EXT_NATIVE__GMBreath_invocation_handler(char* __ret_buffer, double __ret_buffer_length);

// Internal function used for queueing buffers to native code
GMEXPORT double __EXT_NATIVE__GMBreath_queue_buffer(char* __arg_buffer, double __arg_buffer_length);

GMEXPORT char* __EXT_NATIVE__breath_get_version();
GMEXPORT double __EXT_NATIVE__breath_permission();
GMEXPORT double __EXT_NATIVE__breath_request_permission(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_start(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_stop();
GMEXPORT double __EXT_NATIVE__breath_is_running();
GMEXPORT double __EXT_NATIVE__breath_shutdown();
GMEXPORT char* __EXT_NATIVE__breath_last_error();
GMEXPORT double __EXT_NATIVE__breath_device_count();
GMEXPORT char* __EXT_NATIVE__breath_device_name(double index);
GMEXPORT double __EXT_NATIVE__breath_enable(double detector, double on);
GMEXPORT double __EXT_NATIVE__breath_is_enabled(double detector);
GMEXPORT double __EXT_NATIVE__breath_set_option(double option, double value);
GMEXPORT double __EXT_NATIVE__breath_get_option(double option);
GMEXPORT double __EXT_NATIVE__breath_axis(double axis);
GMEXPORT double __EXT_NATIVE__breath_get_blow(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_get_claps(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_get_voice(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_get_hand(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_get_info(char* __ret_buffer, double __ret_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_calibrate(double seconds);
GMEXPORT double __EXT_NATIVE__breath_calibrate_vowel(double vowel, double seconds);
GMEXPORT double __EXT_NATIVE__breath_calibrate_blow(double seconds);
GMEXPORT double __EXT_NATIVE__breath_calibrate_cancel();
GMEXPORT char* __EXT_NATIVE__breath_calibration_save();
GMEXPORT double __EXT_NATIVE__breath_calibration_load(char* text);
GMEXPORT double __EXT_NATIVE__breath_calibration_reset();
GMEXPORT double __EXT_NATIVE__breath_ignore(double seconds);
GMEXPORT double __EXT_NATIVE__breath_clap_pattern_add(char* name, char* pattern);
GMEXPORT double __EXT_NATIVE__breath_clap_pattern_remove(char* name);
GMEXPORT double __EXT_NATIVE__breath_clap_pattern_clear();
GMEXPORT double __EXT_NATIVE__breath_feed(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_feed_reference(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_simulate(char* __arg_buffer, double __arg_buffer_length);
GMEXPORT double __EXT_NATIVE__breath_simulate_room(double noise, double sonar);
GMEXPORT double __EXT_NATIVE__breath_simulate_run(double seconds);
GMEXPORT double __EXT_NATIVE__breath_pending();

