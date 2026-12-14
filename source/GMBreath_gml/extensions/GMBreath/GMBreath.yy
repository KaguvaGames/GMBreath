{
  "$GMExtension": "",
  "%Name": "GMBreath",
  "androidactivityinject": null,
  "androidclassname": "GMBreath",
  "androidcodeinjection": "",
  "androidinject": null,
  "androidmanifestinject": null,
  "androidPermissions": [
    "android.permission.RECORD_AUDIO"
  ],
  "androidProps": true,
  "androidsourcedir": "",
  "author": "",
  "classname": "GMBreath",
  "copyToTargets": -1,
  "description": "Blow, claps, vowels and sonar hands from the microphone",
  "exportToGame": true,
  "extensionVersion": "1.0.0",
  "files": [
    {
      "$GMExtensionFile": "v1",
      "%Name": "",
      "constants": [],
      "copyToTargets": -1,
      "filename": "GMBreath.ext",
      "final": "breath_shutdown",
      "functions": [
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_get_version",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__breath_get_version",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_get_version",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_permission",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_permission",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_permission",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_request_permission",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_request_permission",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_request_permission",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_start",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_start",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_start",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_stop",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_stop",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_stop",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_is_running",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_is_running",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_is_running",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_shutdown",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_shutdown",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_shutdown",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_last_error",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__breath_last_error",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_last_error",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_device_count",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_device_count",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_device_count",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_device_name",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} index\n@returns {String}",
          "externalName": "__EXT_NATIVE__breath_device_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_device_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_enable",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} detector\n@param {Real} on\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_enable",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_enable",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_is_enabled",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} detector\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_is_enabled",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_is_enabled",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_set_option",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} option\n@param {Real} value\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_set_option",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_set_option",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_get_option",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} option\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_option",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_get_option",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_axis",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} axis\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_axis",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_axis",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_get_blow",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_blow",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_get_blow",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_get_claps",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_claps",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_get_claps",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_get_voice",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_voice",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_get_voice",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_get_hand",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_hand",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_get_hand",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_get_info",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _ret_buffer\n@param {Real} _ret_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_get_info",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_get_info",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibrate",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} seconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibrate",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibrate",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibrate_vowel",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} vowel\n@param {Real} seconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibrate_vowel",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibrate_vowel",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibrate_blow",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} seconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibrate_blow",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibrate_blow",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibrate_cancel",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibrate_cancel",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibrate_cancel",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibration_save",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__breath_calibration_save",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibration_save",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibration_load",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} text\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibration_load",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibration_load",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_calibration_reset",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_calibration_reset",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_calibration_reset",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_ignore",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} seconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_ignore",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_ignore",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_clap_pattern_add",
          "argCount": 2,
          "args": [
            1,
            1
          ],
          "documentation": "@param {String} name\n@param {String} pattern\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_clap_pattern_add",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_clap_pattern_add",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_clap_pattern_remove",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} name\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_clap_pattern_remove",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_clap_pattern_remove",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_clap_pattern_clear",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_clap_pattern_clear",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_clap_pattern_clear",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_feed",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_feed",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_feed",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_feed_reference",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_feed_reference",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_feed_reference",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__breath_simulate",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _arg_buffer\n@param {Real} _arg_buffer_length\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_simulate",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__breath_simulate",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_simulate_room",
          "argCount": 2,
          "args": [
            2,
            2
          ],
          "documentation": "@param {Real} noise\n@param {Real} sonar\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_simulate_room",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_simulate_room",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_simulate_run",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} seconds\n@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_simulate_run",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_simulate_run",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "breath_pending",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__breath_pending",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "breath_pending",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__GMBreath_invocation_handler",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _buffer_ptr\n@param {Real} _buffer_size",
          "externalName": "__EXT_NATIVE__GMBreath_invocation_handler",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__GMBreath_invocation_handler",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__GMBreath_queue_buffer",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {Pointer} _buffer_ptr\n@param {Real} _buffer_size",
          "externalName": "__EXT_NATIVE__GMBreath_queue_buffer",
          "help": "",
          "hidden": true,
          "kind": 4,
          "name": "__GMBreath_queue_buffer",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        }
      ],
      "init": "",
      "kind": 4,
      "name": "",
      "origname": "",
      "ProxyFiles": [
        {
          "$GMProxyFile": "",
          "%Name": "GMBreath.js",
          "name": "GMBreath.js",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 5
        },
        {
          "$GMProxyFile": "",
          "%Name": "GMBreath.dll",
          "name": "GMBreath.dll",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 6
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMBreath.dylib",
          "name": "libGMBreath.dylib",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 1
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMBreath.so",
          "name": "libGMBreath.so",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 7
        }
      ],
      "resourceType": "GMExtensionFile",
      "resourceVersion": "2.0",
      "uncompress": false,
      "usesRunnerInterface": false
    }
  ],
  "gradleinject": null,
  "hasConvertedCodeInjection": true,
  "helpfile": "",
  "HTML5CodeInjection": "",
  "html5Props": false,
  "IncludedResources": [],
  "installdir": "",
  "iosCocoaPodDependencies": "",
  "iosCocoaPods": "",
  "ioscodeinjection": "\u003CYYIosPlist\u003E\u003Ckey\u003ENSMicrophoneUsageDescription\u003C/key\u003E\u003Cstring\u003EYou play by blowing, clapping and singing. Nothing is recorded or sent.\u003C/string\u003E\u003C/YYIosPlist\u003E",
  "iosdelegatename": "",
  "iosplistinject": "",
  "iosProps": true,
  "iosSystemFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "AVFoundation.framework",
      "embed": 0,
      "name": "AVFoundation.framework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    },
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "AudioToolbox.framework",
      "embed": 0,
      "name": "AudioToolbox.framework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    },
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "CoreAudio.framework",
      "embed": 0,
      "name": "CoreAudio.framework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    },
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "Foundation.framework",
      "embed": 0,
      "name": "Foundation.framework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "iosThirdPartyFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "GMBreath.xcframework",
      "embed": 0,
      "name": "GMBreath.xcframework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "license": "Zlib",
  "maccompilerflags": "",
  "maclinkerflags": "-ObjC",
  "macsourcedir": "",
  "name": "GMBreath",
  "options": [],
  "optionsFile": "options.json",
  "packageId": "",
  "parent": {
    "name": "GMBreath",
    "path": "folders/GMBreath.yy"
  },
  "productId": "",
  "resourceType": "GMExtension",
  "resourceVersion": "2.0",
  "sourcedir": "",
  "supportedTargets": -1,
  "tvosclassname": null,
  "tvosCocoaPodDependencies": "",
  "tvosCocoaPods": "",
  "tvoscodeinjection": "",
  "tvosdelegatename": null,
  "tvosmaccompilerflags": "",
  "tvosmaclinkerflags": "",
  "tvosplistinject": null,
  "tvosProps": false,
  "tvosSystemFrameworkEntries": [],
  "tvosThirdPartyFrameworkEntries": []
}