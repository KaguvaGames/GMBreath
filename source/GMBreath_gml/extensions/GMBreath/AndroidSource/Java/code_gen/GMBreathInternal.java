package ${YYAndroidPackageName};
import static com.gamemaker.ExtensionCore.ExtBridge.GMBreathBridge.*;
import java.lang.String;
import java.nio.ByteBuffer;

public class GMBreathInternal extends RunnerSocial {
    public double __EXT_NATIVE__GMBreath_invocation_handler(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__GMBreath_invocation_handler(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__GMBreath_queue_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__GMBreath_queue_buffer(__arg_buffer, __arg_buffer_length);
    }
    public String __EXT_NATIVE__breath_get_version()
    {
        return __EXT_JNI__breath_get_version();
    }
    public double __EXT_NATIVE__breath_permission()
    {
        return __EXT_JNI__breath_permission();
    }
    public double __EXT_NATIVE__breath_request_permission(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__breath_request_permission(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__breath_start(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__breath_start(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__breath_stop()
    {
        return __EXT_JNI__breath_stop();
    }
    public double __EXT_NATIVE__breath_is_running()
    {
        return __EXT_JNI__breath_is_running();
    }
    public double __EXT_NATIVE__breath_shutdown()
    {
        return __EXT_JNI__breath_shutdown();
    }
    public String __EXT_NATIVE__breath_last_error()
    {
        return __EXT_JNI__breath_last_error();
    }
    public double __EXT_NATIVE__breath_device_count()
    {
        return __EXT_JNI__breath_device_count();
    }
    public String __EXT_NATIVE__breath_device_name(double index)
    {
        return __EXT_JNI__breath_device_name(index);
    }
    public double __EXT_NATIVE__breath_enable(double detector, double on)
    {
        return __EXT_JNI__breath_enable(detector, on);
    }
    public double __EXT_NATIVE__breath_is_enabled(double detector)
    {
        return __EXT_JNI__breath_is_enabled(detector);
    }
    public double __EXT_NATIVE__breath_set_option(double option, double value)
    {
        return __EXT_JNI__breath_set_option(option, value);
    }
    public double __EXT_NATIVE__breath_get_option(double option)
    {
        return __EXT_JNI__breath_get_option(option);
    }
    public double __EXT_NATIVE__breath_axis(double axis)
    {
        return __EXT_JNI__breath_axis(axis);
    }
    public double __EXT_NATIVE__breath_get_blow(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__breath_get_blow(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__breath_get_claps(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__breath_get_claps(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__breath_get_voice(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__breath_get_voice(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__breath_get_hand(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__breath_get_hand(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__breath_get_info(ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__breath_get_info(__ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__breath_calibrate(double seconds)
    {
        return __EXT_JNI__breath_calibrate(seconds);
    }
    public double __EXT_NATIVE__breath_calibrate_vowel(double vowel, double seconds)
    {
        return __EXT_JNI__breath_calibrate_vowel(vowel, seconds);
    }
    public double __EXT_NATIVE__breath_calibrate_blow(double seconds)
    {
        return __EXT_JNI__breath_calibrate_blow(seconds);
    }
    public double __EXT_NATIVE__breath_calibrate_cancel()
    {
        return __EXT_JNI__breath_calibrate_cancel();
    }
    public String __EXT_NATIVE__breath_calibration_save()
    {
        return __EXT_JNI__breath_calibration_save();
    }
    public double __EXT_NATIVE__breath_calibration_load(String text)
    {
        return __EXT_JNI__breath_calibration_load(text);
    }
    public double __EXT_NATIVE__breath_calibration_reset()
    {
        return __EXT_JNI__breath_calibration_reset();
    }
    public double __EXT_NATIVE__breath_ignore(double seconds)
    {
        return __EXT_JNI__breath_ignore(seconds);
    }
    public double __EXT_NATIVE__breath_clap_pattern_add(String name, String pattern)
    {
        return __EXT_JNI__breath_clap_pattern_add(name, pattern);
    }
    public double __EXT_NATIVE__breath_clap_pattern_remove(String name)
    {
        return __EXT_JNI__breath_clap_pattern_remove(name);
    }
    public double __EXT_NATIVE__breath_clap_pattern_clear()
    {
        return __EXT_JNI__breath_clap_pattern_clear();
    }
    public double __EXT_NATIVE__breath_feed(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__breath_feed(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__breath_feed_reference(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__breath_feed_reference(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__breath_simulate(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__breath_simulate(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__breath_simulate_room(double noise, double sonar)
    {
        return __EXT_JNI__breath_simulate_room(noise, sonar);
    }
    public double __EXT_NATIVE__breath_simulate_run(double seconds)
    {
        return __EXT_JNI__breath_simulate_run(seconds);
    }
    public double __EXT_NATIVE__breath_pending()
    {
        return __EXT_JNI__breath_pending();
    }
}