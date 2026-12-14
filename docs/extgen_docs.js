/**
 * @function_partial breath_get_version
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial breath_permission
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_request_permission
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_start
 * @param {Struct.BreathOptions} [options]
 * @param {Function} [callback]
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_stop
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_is_running
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial breath_shutdown
 * @function_end
 */

/**
 * @function_partial breath_last_error
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial breath_device_count
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_device_name
 * @param {Real} index
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial breath_enable
 * @param {Real} detector
 * @param {Bool} on
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_is_enabled
 * @param {Real} detector
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial breath_set_option
 * @param {Real} option
 * @param {Real} value
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_get_option
 * @param {Real} option
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_axis
 * @param {Real} axis
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_get_blow
 * @returns {Struct.BreathBlow}
 * @function_end
 */

/**
 * @function_partial breath_get_claps
 * @returns {Struct.BreathClaps}
 * @function_end
 */

/**
 * @function_partial breath_get_voice
 * @returns {Struct.BreathVoice}
 * @function_end
 */

/**
 * @function_partial breath_get_hand
 * @returns {Struct.BreathHand}
 * @function_end
 */

/**
 * @function_partial breath_get_info
 * @returns {Struct.BreathInfo}
 * @function_end
 */

/**
 * @function_partial breath_calibrate
 * @param {Real} seconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_calibrate_vowel
 * @param {Real} vowel
 * @param {Real} seconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_calibrate_blow
 * @param {Real} seconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_calibrate_cancel
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_calibration_save
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial breath_calibration_load
 * @param {String} text
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_calibration_reset
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_ignore
 * @param {Real} seconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_clap_pattern_add
 * @param {String} name
 * @param {String} pattern
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_clap_pattern_remove
 * @param {String} name
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial breath_clap_pattern_clear
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_feed
 * @param {Buffer} samples
 * @param {Real} offset
 * @param {Real} count
 * @param {Real} rate
 * @param {Real} format
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_feed_reference
 * @param {Buffer} samples
 * @param {Real} offset
 * @param {Real} count
 * @param {Real} rate
 * @param {Real} format
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_simulate
 * @param {Struct.BreathSimulated} sound
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_simulate_room
 * @param {Real} noise
 * @param {Bool} sonar
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_simulate_run
 * @param {Real} seconds
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial breath_pending
 * @returns {Real}
 * @function_end
 */

/**
 * @struct_partial BreathOptions
 * @member {Bool} [blow]
 * @member {Bool} [claps]
 * @member {Bool} [voice]
 * @member {Bool} [sonar]
 * @member {Enum.BreathSource} [source]
 * @member {String} [device]
 * @member {Bool} [game_sound]
 * @struct_end
 */

/**
 * @struct_partial BreathEvent
 * @member {Enum.BreathEventType} type
 * @member {Real} value
 * @member {Real} duration
 * @member {Real} count
 * @member {Real} vowel
 * @member {String} name
 * @member {Real} time
 * @member {Real} age
 * @struct_end
 */

/**
 * @struct_partial BreathBlow
 * @member {Bool} active
 * @member {Real} strength
 * @member {Real} time
 * @member {Real} wind
 * @struct_end
 */

/**
 * @struct_partial BreathClaps
 * @member {Real} count
 * @member {Real} total
 * @member {Real} strength
 * @member {Real} tempo
 * @member {Real} since
 * @struct_end
 */

/**
 * @struct_partial BreathVoice
 * @member {Bool} active
 * @member {Real} pitch
 * @member {Real} note
 * @member {Real} pitch_axis
 * @member {Real} loudness
 * @member {Real} vowel
 * @member {Real} sure
 * @member {Bool} steady
 * @member {Real} x
 * @member {Real} y
 * @member {Real} time
 * @member {Real} a
 * @member {Real} e
 * @member {Real} i
 * @member {Real} o
 * @member {Real} u
 * @struct_end
 */

/**
 * @struct_partial BreathHand
 * @member {Bool} ready
 * @member {Bool} unavailable
 * @member {Bool} moving
 * @member {Real} speed
 * @member {Real} travel
 * @member {Real} position
 * @member {Real} signal
 * @struct_end
 */

/**
 * @struct_partial BreathInfo
 * @member {Bool} running
 * @member {Real} source
 * @member {String} device
 * @member {Real} rate
 * @member {Real} time
 * @member {Real} level
 * @member {Real} noise
 * @member {Real} echo
 * @member {Bool} game_sound
 * @member {Bool} clipping
 * @member {Bool} ready
 * @member {Bool} ignoring
 * @member {Bool} calibrating
 * @member {Real} load
 * @member {Real} lost
 * @struct_end
 */

/**
 * @struct_partial BreathSimulated
 * @member {Enum.BreathSound} sound
 * @member {Real} [seconds]
 * @member {Real} [strength]
 * @member {Real} [pitch]
 * @member {Enum.BreathVowel} [vowel]
 * @member {Real} [mouth]
 * @member {Bool} [speakers]
 * @struct_end
 */

/**
 * @enum_partial BreathError
 * @member Ok
 * @member NotRunning
 * @member NoPermission
 * @member NoMicrophone
 * @member InvalidArgument
 * @member Busy
 * @member Unsupported
 * @member Failed
 * @enum_end
 */

/**
 * @enum_partial BreathDetector
 * @member Blow
 * @member Clap
 * @member Voice
 * @member Sonar
 * @enum_end
 */

/**
 * @enum_partial BreathEventType
 * @member Started
 * @member Stopped
 * @member Failed
 * @member Calibrated
 * @member BlowStart
 * @member BlowEnd
 * @member Clap
 * @member ClapsEnd
 * @member ClapPattern
 * @member VoiceStart
 * @member VoiceEnd
 * @member Vowel
 * @member SonarReady
 * @member SonarUnavailable
 * @member HandNear
 * @member HandAway
 * @enum_end
 */

/**
 * @enum_partial BreathVowel
 * @member None
 * @member A
 * @member E
 * @member I
 * @member O
 * @member U
 * @enum_end
 */

/**
 * @enum_partial BreathAxis
 * @member Blow
 * @member Loudness
 * @member Pitch
 * @member VowelX
 * @member VowelY
 * @member Hand
 * @member HandSpeed
 * @member Level
 * @enum_end
 */

/**
 * @enum_partial BreathCalibration
 * @member Room
 * @member Vowel
 * @member Blow
 * @enum_end
 */

/**
 * @enum_partial BreathOption
 * @member SensitivityBlow
 * @member SensitivityClap
 * @member SensitivityVoice
 * @member SensitivitySonar
 * @member BlowMinTime
 * @member BlowFull
 * @member ClapGap
 * @member VoiceMinTime
 * @member VowelHold
 * @member PitchCenter
 * @member PitchRange
 * @member Smoothing
 * @member SonarVolume
 * @member SonarFrequency
 * @member SonarRange
 * @member InputGain
 * @enum_end
 */

/**
 * @enum_partial BreathPermission
 * @member Unknown
 * @member Granted
 * @member Denied
 * @enum_end
 */

/**
 * @enum_partial BreathSource
 * @member Microphone
 * @member Feed
 * @member Simulation
 * @enum_end
 */

/**
 * @enum_partial BreathFormat
 * @member Int16
 * @member Float32
 * @enum_end
 */

/**
 * @enum_partial BreathSound
 * @member Quiet
 * @member Blow
 * @member Clap
 * @member Sing
 * @member Talk
 * @member Wind
 * @member Music
 * @member Shh
 * @member Knock
 * @member Click
 * @member Fan
 * @member Applause
 * @member HandNear
 * @member HandAway
 * @enum_end
 */

