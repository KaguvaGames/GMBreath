package com.gamemaker.GMBreath;

import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.SharedPreferences;
import android.content.pm.PackageManager;
import android.media.AudioManager;

/** Asks the player for the microphone. Called by C++ (src/host/br_android.cpp), on any thread. */
public final class GMBreathAndroid {

    public interface ActivitySource { Activity get(); }

    private static final int REQUEST = 0x6B7E; // a 16-bit code no other extension uses
    private static ActivitySource source;

    static { System.loadLibrary("GMBreath"); }

    private static native void nativeSetup();
    private static native void nativePermission(boolean granted);

    public static void setup(ActivitySource s) {
        source = s;
        nativeSetup();
    }

    private static Activity activity() { return source == null ? null : source.get(); }
    private static SharedPreferences kept(Activity a) { return a.getSharedPreferences("GMBreath", Context.MODE_PRIVATE); }

    /** BreathPermission: 0 not asked yet, 1 granted, 2 refused. */
    public static int permission() {
        Activity a = activity();
        if (a == null) return 0;
        if (a.checkSelfPermission(Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED) return 1;
        return kept(a).getBoolean("asked", false) ? 2 : 0;
    }

    public static int request() {
        final Activity a = activity();
        if (a == null) { nativePermission(false); return 0; }
        a.runOnUiThread(() -> {
            if (permission() == 1) { nativePermission(true); return; }
            a.requestPermissions(new String[] { Manifest.permission.RECORD_AUDIO }, REQUEST); // refused twice: Android answers at once
        });
        return 0;
    }

    public static void onPermissionResult(int requestCode, String[] permissions, int[] results) {
        if (requestCode != REQUEST) return;
        boolean granted = false;
        for (int i = 0; permissions != null && results != null && i < permissions.length && i < results.length; i++)
            if (Manifest.permission.RECORD_AUDIO.equals(permissions[i])) granted = results[i] == PackageManager.PERMISSION_GRANTED;
        Activity a = activity();
        if (a != null && results != null && results.length > 0) kept(a).edit().putBoolean("asked", true).apply();
        nativePermission(granted);
    }

    /** 1: this device has a microphone path without any processing. */
    public static int unprocessed() {
        Activity a = activity();
        if (a == null) return 0;
        AudioManager m = (AudioManager) a.getSystemService(Context.AUDIO_SERVICE);
        return m != null && "true".equals(m.getProperty(AudioManager.PROPERTY_SUPPORT_AUDIO_SOURCE_UNPROCESSED)) ? 1 : 0;
    }
}
