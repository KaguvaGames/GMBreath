// ##### extgen :: Auto-generated file do not edit!! #####

#import "GMBreathInternal_ios.h"
#import "native/GMBreathInternal_exports.h"
#import <objc/runtime.h>


extern "C" const char* extOptGetString(char* _ext, char* _opt);

// Adapter: matches const signature expected by the C++ API
static const char* ExtOptGetString(const char* ext, const char* opt)
{
    return extOptGetString(const_cast<char*>(ext), const_cast<char*>(opt));
}

static BOOL GMIsSubclassOf(Class cls, Class base)
{
    for (Class c = cls; c != Nil; c = class_getSuperclass(c)) {
        if (c == base) return YES;
    }
    return NO;
}

static void GMInjectSelectorsIntoSubclass(Class subclass, Class base)
{
    // Build set of methods already defined on subclass
    unsigned subCount = 0;
    Method *subList = class_copyMethodList(subclass, &subCount);

    CFMutableSetRef owned = CFSetCreateMutable(kCFAllocatorDefault, 0, NULL);
    for (unsigned i = 0; i < subCount; ++i) {
        CFSetAddValue(owned, method_getName(subList[i]));
    }

    // Walk base class methods
    unsigned baseCount = 0;
    Method *baseList = class_copyMethodList(base, &baseCount);

    for (unsigned i = 0; i < baseCount; ++i) {
        SEL sel = method_getName(baseList[i]);
        const char *name = sel_getName(sel);

        // Only inject extension selectors (methods prefixed with __EXT_NATIVE__)
        if (!name || strncmp(name, "__EXT_NATIVE__", 13) != 0) continue;

        // Add only if subclass doesn't already have it
        if (!CFSetContainsValue(owned, sel)) {
            IMP imp = method_getImplementation(baseList[i]);
            const char *types = method_getTypeEncoding(baseList[i]);
            if (class_addMethod(subclass, sel, imp, types)) {
                CFSetAddValue(owned, sel);
            }
        }
    }

    if (subList) free(subList);
    if (baseList) free(baseList);
    if (owned) CFRelease(owned);
}

@implementation GMBreathInternal

+ (void)load
{
    // Find all loaded classes
    int num = objc_getClassList(NULL, 0);
    if (num <= 0) return;

    Class *classes = (Class *)malloc(sizeof(Class) * (unsigned)num);
    num = objc_getClassList(classes, num);

    Class base = [GMBreathInternal class];

    for (int i = 0; i < num; ++i) {
        Class cls = classes[i];
        if (cls == base) continue;

        // We only care about direct or indirect subclasses
        if (GMIsSubclassOf(cls, base)) {
            GMInjectSelectorsIntoSubclass(cls, base);
        }
    }

    free(classes);

    gm::details::GMRTRunnerInterface ri{};
    ri.ExtOptGetString = &ExtOptGetString;
    GMExtensionInitialise(&ri, sizeof(ri));
}

- (char*)__EXT_NATIVE__breath_get_version
{
    return __EXT_NATIVE__breath_get_version();
}
- (double)__EXT_NATIVE__breath_permission
{
    return __EXT_NATIVE__breath_permission();
}
- (double)__EXT_NATIVE__breath_request_permission:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__breath_request_permission(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__breath_start:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__breath_start(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__breath_stop
{
    return __EXT_NATIVE__breath_stop();
}
- (double)__EXT_NATIVE__breath_is_running
{
    return __EXT_NATIVE__breath_is_running();
}
- (double)__EXT_NATIVE__breath_shutdown
{
    return __EXT_NATIVE__breath_shutdown();
}
- (char*)__EXT_NATIVE__breath_last_error
{
    return __EXT_NATIVE__breath_last_error();
}
- (double)__EXT_NATIVE__breath_device_count
{
    return __EXT_NATIVE__breath_device_count();
}
- (char*)__EXT_NATIVE__breath_device_name:(double)index
{
    return __EXT_NATIVE__breath_device_name(index);
}
- (double)__EXT_NATIVE__breath_enable:(double)detector arg1:(double)on
{
    return __EXT_NATIVE__breath_enable(detector, on);
}
- (double)__EXT_NATIVE__breath_is_enabled:(double)detector
{
    return __EXT_NATIVE__breath_is_enabled(detector);
}
- (double)__EXT_NATIVE__breath_set_option:(double)option arg1:(double)value
{
    return __EXT_NATIVE__breath_set_option(option, value);
}
- (double)__EXT_NATIVE__breath_get_option:(double)option
{
    return __EXT_NATIVE__breath_get_option(option);
}
- (double)__EXT_NATIVE__breath_axis:(double)axis
{
    return __EXT_NATIVE__breath_axis(axis);
}
- (double)__EXT_NATIVE__breath_get_blow:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__breath_get_blow(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__breath_get_claps:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__breath_get_claps(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__breath_get_voice:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__breath_get_voice(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__breath_get_hand:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__breath_get_hand(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__breath_get_info:(char*)__ret_buffer arg1:(double)__ret_buffer_length
{
    return __EXT_NATIVE__breath_get_info(__ret_buffer, __ret_buffer_length);
}
- (double)__EXT_NATIVE__breath_calibrate:(double)seconds
{
    return __EXT_NATIVE__breath_calibrate(seconds);
}
- (double)__EXT_NATIVE__breath_calibrate_vowel:(double)vowel arg1:(double)seconds
{
    return __EXT_NATIVE__breath_calibrate_vowel(vowel, seconds);
}
- (double)__EXT_NATIVE__breath_calibrate_blow:(double)seconds
{
    return __EXT_NATIVE__breath_calibrate_blow(seconds);
}
- (double)__EXT_NATIVE__breath_calibrate_cancel
{
    return __EXT_NATIVE__breath_calibrate_cancel();
}
- (char*)__EXT_NATIVE__breath_calibration_save
{
    return __EXT_NATIVE__breath_calibration_save();
}
- (double)__EXT_NATIVE__breath_calibration_load:(char*)text
{
    return __EXT_NATIVE__breath_calibration_load(text);
}
- (double)__EXT_NATIVE__breath_calibration_reset
{
    return __EXT_NATIVE__breath_calibration_reset();
}
- (double)__EXT_NATIVE__breath_ignore:(double)seconds
{
    return __EXT_NATIVE__breath_ignore(seconds);
}
- (double)__EXT_NATIVE__breath_clap_pattern_add:(char*)name arg1:(char*)pattern
{
    return __EXT_NATIVE__breath_clap_pattern_add(name, pattern);
}
- (double)__EXT_NATIVE__breath_clap_pattern_remove:(char*)name
{
    return __EXT_NATIVE__breath_clap_pattern_remove(name);
}
- (double)__EXT_NATIVE__breath_clap_pattern_clear
{
    return __EXT_NATIVE__breath_clap_pattern_clear();
}
- (double)__EXT_NATIVE__breath_feed:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__breath_feed(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__breath_feed_reference:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__breath_feed_reference(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__breath_simulate:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__breath_simulate(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__breath_simulate_room:(double)noise arg1:(double)sonar
{
    return __EXT_NATIVE__breath_simulate_room(noise, sonar);
}
- (double)__EXT_NATIVE__breath_simulate_run:(double)seconds
{
    return __EXT_NATIVE__breath_simulate_run(seconds);
}
- (double)__EXT_NATIVE__breath_pending
{
    return __EXT_NATIVE__breath_pending();
}
- (double)__EXT_NATIVE__GMBreath_invocation_handler:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__GMBreath_invocation_handler(__arg_buffer, __arg_buffer_length);
}
- (double)__EXT_NATIVE__GMBreath_queue_buffer:(char*)__arg_buffer arg1:(double)__arg_buffer_length
{
    return __EXT_NATIVE__GMBreath_queue_buffer(__arg_buffer, __arg_buffer_length);
}
@end

