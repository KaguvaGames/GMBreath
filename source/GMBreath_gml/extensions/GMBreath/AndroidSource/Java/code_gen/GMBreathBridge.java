package com.gamemaker.ExtensionCore.ExtBridge;
import java.lang.String;
import java.nio.ByteBuffer;
import ${YYAndroidPackageName}.GMExtUtils;

public final class GMBreathBridge {
    static {
        // this is the extension lib name
        System.loadLibrary("GMBreath");
        nativeRegister();
    }
    // this registers the native functions on the C++ layer
    private static native void nativeRegister();

    public static String __EXT_JAVA__GetExtensionOption(String extName, String optName)
    {
        return GMExtUtils.GetExtensionOption(extName, optName);
    }

    public static native double __EXT_JNI__GMBreath_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__GMBreath_queue_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native String __EXT_JNI__breath_get_version();
    public static native double __EXT_JNI__breath_permission();
    public static native double __EXT_JNI__breath_request_permission(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__breath_start(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__breath_stop();
    public static native double __EXT_JNI__breath_is_running();
    public static native double __EXT_JNI__breath_shutdown();
    public static native String __EXT_JNI__breath_last_error();
    public static native double __EXT_JNI__breath_device_count();
    public static native String __EXT_JNI__breath_device_name(double index);
    public static native double __EXT_JNI__breath_enable(double detector, double on);
    public static native double __EXT_JNI__breath_is_enabled(double detector);
    public static native double __EXT_JNI__breath_set_option(double option, double value);
    public static native double __EXT_JNI__breath_get_option(double option);
    public static native double __EXT_JNI__breath_axis(double axis);
    public static native double __EXT_JNI__breath_get_blow(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__breath_get_claps(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__breath_get_voice(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__breath_get_hand(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__breath_get_info(ByteBuffer __ret_buffer, double __ret_buffer_length);
    public static native double __EXT_JNI__breath_calibrate(double seconds);
    public static native double __EXT_JNI__breath_calibrate_vowel(double vowel, double seconds);
    public static native double __EXT_JNI__breath_calibrate_blow(double seconds);
    public static native double __EXT_JNI__breath_calibrate_cancel();
    public static native String __EXT_JNI__breath_calibration_save();
    public static native double __EXT_JNI__breath_calibration_load(String text);
    public static native double __EXT_JNI__breath_calibration_reset();
    public static native double __EXT_JNI__breath_ignore(double seconds);
    public static native double __EXT_JNI__breath_clap_pattern_add(String name, String pattern);
    public static native double __EXT_JNI__breath_clap_pattern_remove(String name);
    public static native double __EXT_JNI__breath_clap_pattern_clear();
    public static native double __EXT_JNI__breath_feed(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__breath_feed_reference(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__breath_simulate(ByteBuffer __arg_buffer, double __arg_buffer_length);
    public static native double __EXT_JNI__breath_simulate_room(double noise, double sonar);
    public static native double __EXT_JNI__breath_simulate_run(double seconds);
    public static native double __EXT_JNI__breath_pending();
}