package ${YYAndroidPackageName};

import com.gamemaker.GMBreath.GMBreathAndroid;

/** GMBreath on Android. The functions go straight to C++ (code_gen); this class only passes on the player's answer. */
public final class GMBreath extends GMBreathInternal {

    public GMBreath() { GMBreathAndroid.setup(() -> RunnerActivity.CurrentActivity); }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        GMBreathAndroid.onPermissionResult(requestCode, permissions, grantResults);
    }
}
