// ##### extgen :: Auto-generated file do not edit!! #####

#import <Foundation/Foundation.h>

@interface GMBreathInternal : NSObject
- (char*)__EXT_NATIVE__breath_get_version;
- (double)__EXT_NATIVE__breath_permission;
- (double)__EXT_NATIVE__breath_request_permission:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__breath_start:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__breath_stop;
- (double)__EXT_NATIVE__breath_is_running;
- (double)__EXT_NATIVE__breath_shutdown;
- (char*)__EXT_NATIVE__breath_last_error;
- (double)__EXT_NATIVE__breath_device_count;
- (char*)__EXT_NATIVE__breath_device_name:(double)index;
- (double)__EXT_NATIVE__breath_enable:(double)detector arg1:(double)on;
- (double)__EXT_NATIVE__breath_is_enabled:(double)detector;
- (double)__EXT_NATIVE__breath_set_option:(double)option arg1:(double)value;
- (double)__EXT_NATIVE__breath_get_option:(double)option;
- (double)__EXT_NATIVE__breath_axis:(double)axis;
- (double)__EXT_NATIVE__breath_get_blow:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__breath_get_claps:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__breath_get_voice:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__breath_get_hand:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__breath_get_info:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__breath_calibrate:(double)seconds;
- (double)__EXT_NATIVE__breath_calibrate_vowel:(double)vowel arg1:(double)seconds;
- (double)__EXT_NATIVE__breath_calibrate_blow:(double)seconds;
- (double)__EXT_NATIVE__breath_calibrate_cancel;
- (char*)__EXT_NATIVE__breath_calibration_save;
- (double)__EXT_NATIVE__breath_calibration_load:(char*)text;
- (double)__EXT_NATIVE__breath_calibration_reset;
- (double)__EXT_NATIVE__breath_ignore:(double)seconds;
- (double)__EXT_NATIVE__breath_clap_pattern_add:(char*)name arg1:(char*)pattern;
- (double)__EXT_NATIVE__breath_clap_pattern_remove:(char*)name;
- (double)__EXT_NATIVE__breath_clap_pattern_clear;
- (double)__EXT_NATIVE__breath_feed:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__breath_feed_reference:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__breath_simulate:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
- (double)__EXT_NATIVE__breath_simulate_room:(double)noise arg1:(double)sonar;
- (double)__EXT_NATIVE__breath_simulate_run:(double)seconds;
- (double)__EXT_NATIVE__breath_pending;
- (double)__EXT_NATIVE__GMBreath_invocation_handler:(char*)__ret_buffer arg1:(double)__ret_buffer_length;
- (double)__EXT_NATIVE__GMBreath_queue_buffer:(char*)__arg_buffer arg1:(double)__arg_buffer_length;
@end

