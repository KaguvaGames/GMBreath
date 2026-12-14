// ##### extgen :: Auto-generated file do not edit!! #####

// #####################################################################
// # Macros
// #####################################################################

// #####################################################################
// # Enums
// #####################################################################

enum BreathError
{
    Ok = 0,
    NotRunning = -1,
    NoPermission = -2,
    NoMicrophone = -3,
    InvalidArgument = -4,
    Busy = -5,
    Unsupported = -6,
    Failed = -7
}

enum BreathDetector
{
    Blow = 0,
    Clap = 1,
    Voice = 2,
    Sonar = 3
}

enum BreathEventType
{
    Started = 0,
    Stopped = 1,
    Failed = 2,
    Calibrated = 3,
    BlowStart = 4,
    BlowEnd = 5,
    Clap = 6,
    ClapsEnd = 7,
    ClapPattern = 8,
    VoiceStart = 9,
    VoiceEnd = 10,
    Vowel = 11,
    SonarReady = 12,
    SonarUnavailable = 13,
    HandNear = 14,
    HandAway = 15
}

enum BreathVowel
{
    None = -1,
    A = 0,
    E = 1,
    I = 2,
    O = 3,
    U = 4
}

enum BreathAxis
{
    Blow = 0,
    Loudness = 1,
    Pitch = 2,
    VowelX = 3,
    VowelY = 4,
    Hand = 5,
    HandSpeed = 6,
    Level = 7
}

enum BreathCalibration
{
    Room = 1,
    Vowel = 2,
    Blow = 3
}

enum BreathOption
{
    SensitivityBlow = 0,
    SensitivityClap = 1,
    SensitivityVoice = 2,
    SensitivitySonar = 3,
    BlowMinTime = 4,
    BlowFull = 5,
    ClapGap = 6,
    VoiceMinTime = 7,
    VowelHold = 8,
    PitchCenter = 9,
    PitchRange = 10,
    Smoothing = 11,
    SonarVolume = 12,
    SonarFrequency = 13,
    SonarRange = 14,
    InputGain = 15
}

enum BreathPermission
{
    Unknown = 0,
    Granted = 1,
    Denied = 2
}

enum BreathSource
{
    Microphone = 0,
    Feed = 1,
    Simulation = 2
}

enum BreathFormat
{
    Int16 = 0,
    Float32 = 1
}

enum BreathSound
{
    Quiet = 0,
    Blow = 1,
    Clap = 2,
    Sing = 3,
    Talk = 4,
    Wind = 5,
    Music = 6,
    Shh = 7,
    Knock = 8,
    Click = 9,
    Fan = 10,
    Applause = 11,
    HandNear = 12,
    HandAway = 13
}

// #####################################################################
// # Constructors
// #####################################################################

/**
 * @returns {Struct.BreathOptions}
 */
function BreathOptions() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 1123454995;

    self.blow = undefined;
    self.claps = undefined;
    self.voice = undefined;
    self.sonar = undefined;
    self.source = undefined;
    self.device = undefined;
    self.game_sound = undefined;

}

/**
 * @returns {Struct.BreathEvent}
 */
function BreathEvent() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 737885605;

    self.type = undefined;
    self.value = undefined;
    self.duration = undefined;
    self.count = undefined;
    self.vowel = undefined;
    self.name = undefined;
    self.time = undefined;
    self.age = undefined;

}

/**
 * @returns {Struct.BreathBlow}
 */
function BreathBlow() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 3080338079;

    self.active = undefined;
    self.strength = undefined;
    self.time = undefined;
    self.wind = undefined;

}

/**
 * @returns {Struct.BreathClaps}
 */
function BreathClaps() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 1070363134;

    self.count = undefined;
    self.total = undefined;
    self.strength = undefined;
    self.tempo = undefined;
    self.since = undefined;

}

/**
 * @returns {Struct.BreathVoice}
 */
function BreathVoice() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 371994395;

    self.active = undefined;
    self.pitch = undefined;
    self.note = undefined;
    self.pitch_axis = undefined;
    self.loudness = undefined;
    self.vowel = undefined;
    self.sure = undefined;
    self.steady = undefined;
    self.x = undefined;
    self.y = undefined;
    self.time = undefined;
    self.a = undefined;
    self.e = undefined;
    self.i = undefined;
    self.o = undefined;
    self.u = undefined;

}

/**
 * @returns {Struct.BreathHand}
 */
function BreathHand() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 966400734;

    self.ready = undefined;
    self.unavailable = undefined;
    self.moving = undefined;
    self.speed = undefined;
    self.travel = undefined;
    self.position = undefined;
    self.signal = undefined;

}

/**
 * @returns {Struct.BreathInfo}
 */
function BreathInfo() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 1956332899;

    self.running = undefined;
    self.source = undefined;
    self.device = undefined;
    self.rate = undefined;
    self.time = undefined;
    self.level = undefined;
    self.noise = undefined;
    self.echo = undefined;
    self.game_sound = undefined;
    self.clipping = undefined;
    self.ready = undefined;
    self.ignoring = undefined;
    self.calibrating = undefined;
    self.load = undefined;
    self.lost = undefined;

}

/**
 * @returns {Struct.BreathSimulated}
 */
function BreathSimulated() constructor
{
    /**
     * Internally generated hash for quick validation
     * @ignore
     */
    static __uid = 3039735547;

    self.sound = undefined;
    self.seconds = undefined;
    self.strength = undefined;
    self.pitch = undefined;
    self.vowel = undefined;
    self.mouth = undefined;
    self.speakers = undefined;

}

// #####################################################################
// # Codecs
// #####################################################################

/**
 * @func __BreathOptions_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathOptions} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathOptions_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: blow, type: optional<Bool>
        if (is_undefined(self.blow))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.blow)) show_error($"{_where} :: self.blow expected bool", true);
            buffer_write(_buffer, buffer_bool, self.blow);
        }

        // field: claps, type: optional<Bool>
        if (is_undefined(self.claps))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.claps)) show_error($"{_where} :: self.claps expected bool", true);
            buffer_write(_buffer, buffer_bool, self.claps);
        }

        // field: voice, type: optional<Bool>
        if (is_undefined(self.voice))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.voice)) show_error($"{_where} :: self.voice expected bool", true);
            buffer_write(_buffer, buffer_bool, self.voice);
        }

        // field: sonar, type: optional<Bool>
        if (is_undefined(self.sonar))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.sonar)) show_error($"{_where} :: self.sonar expected bool", true);
            buffer_write(_buffer, buffer_bool, self.sonar);
        }

        // field: source, type: optional<enum BreathSource>
        if (is_undefined(self.source))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);

            if (!is_numeric(self.source)) show_error($"{_where} :: self.source expected number", true);
            buffer_write(_buffer, buffer_s32, self.source);
        }

        // field: device, type: optional<String>
        if (is_undefined(self.device))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_string(self.device)) show_error($"{_where} :: self.device expected string", true);
            buffer_write(_buffer, buffer_u32, string_byte_length(self.device));
            buffer_write(_buffer, buffer_string, self.device);
        }

        // field: game_sound, type: optional<Bool>
        if (is_undefined(self.game_sound))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.game_sound)) show_error($"{_where} :: self.game_sound expected bool", true);
            buffer_write(_buffer, buffer_bool, self.game_sound);
        }

    }
}

/**
 * @func __BreathOptions_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathOptions}
 * @ignore
 */
function __BreathOptions_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathOptions();
    with (_inst)
    {
        // field: blow, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.blow = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.blow = undefined;
        }

        // field: claps, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.claps = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.claps = undefined;
        }

        // field: voice, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.voice = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.voice = undefined;
        }

        // field: sonar, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.sonar = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.sonar = undefined;
        }

        // field: source, type: optional<enum BreathSource>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.source = buffer_read(_buffer, buffer_s32);
        }
        else
        {
            self.source = undefined;
        }

        // field: device, type: optional<String>
        if (buffer_read(_buffer, buffer_bool))
        {
            buffer_read(_buffer, buffer_u32);
            self.device = buffer_read(_buffer, buffer_string);
        }
        else
        {
            self.device = undefined;
        }

        // field: game_sound, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.game_sound = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.game_sound = undefined;
        }

    }

    return _inst;
}

/**
 * @func __BreathEvent_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathEvent} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathEvent_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: type, type: enum BreathEventType

        if (!is_numeric(self.type)) show_error($"{_where} :: self.type expected number", true);
        buffer_write(_buffer, buffer_s32, self.type);

        // field: value, type: Float64
        if (!is_numeric(self.value)) show_error($"{_where} :: self.value expected number", true);
        buffer_write(_buffer, buffer_f64, self.value);

        // field: duration, type: Float64
        if (!is_numeric(self.duration)) show_error($"{_where} :: self.duration expected number", true);
        buffer_write(_buffer, buffer_f64, self.duration);

        // field: count, type: Int32
        if (!is_numeric(self.count)) show_error($"{_where} :: self.count expected number", true);
        buffer_write(_buffer, buffer_s32, self.count);

        // field: vowel, type: Int32
        if (!is_numeric(self.vowel)) show_error($"{_where} :: self.vowel expected number", true);
        buffer_write(_buffer, buffer_s32, self.vowel);

        // field: name, type: String
        if (!is_string(self.name)) show_error($"{_where} :: self.name expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.name));
        buffer_write(_buffer, buffer_string, self.name);

        // field: time, type: Float64
        if (!is_numeric(self.time)) show_error($"{_where} :: self.time expected number", true);
        buffer_write(_buffer, buffer_f64, self.time);

        // field: age, type: Float64
        if (!is_numeric(self.age)) show_error($"{_where} :: self.age expected number", true);
        buffer_write(_buffer, buffer_f64, self.age);

    }
}

/**
 * @func __BreathEvent_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathEvent}
 * @ignore
 */
function __BreathEvent_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathEvent();
    with (_inst)
    {
        // field: type, type: enum BreathEventType
        self.type = buffer_read(_buffer, buffer_s32);

        // field: value, type: Float64
        self.value = buffer_read(_buffer, buffer_f64);

        // field: duration, type: Float64
        self.duration = buffer_read(_buffer, buffer_f64);

        // field: count, type: Int32
        self.count = buffer_read(_buffer, buffer_s32);

        // field: vowel, type: Int32
        self.vowel = buffer_read(_buffer, buffer_s32);

        // field: name, type: String
        buffer_read(_buffer, buffer_u32);
        self.name = buffer_read(_buffer, buffer_string);

        // field: time, type: Float64
        self.time = buffer_read(_buffer, buffer_f64);

        // field: age, type: Float64
        self.age = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __BreathBlow_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathBlow} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathBlow_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: active, type: Bool
        if (!is_bool(self.active)) show_error($"{_where} :: self.active expected bool", true);
        buffer_write(_buffer, buffer_bool, self.active);

        // field: strength, type: Float64
        if (!is_numeric(self.strength)) show_error($"{_where} :: self.strength expected number", true);
        buffer_write(_buffer, buffer_f64, self.strength);

        // field: time, type: Float64
        if (!is_numeric(self.time)) show_error($"{_where} :: self.time expected number", true);
        buffer_write(_buffer, buffer_f64, self.time);

        // field: wind, type: Float64
        if (!is_numeric(self.wind)) show_error($"{_where} :: self.wind expected number", true);
        buffer_write(_buffer, buffer_f64, self.wind);

    }
}

/**
 * @func __BreathBlow_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathBlow}
 * @ignore
 */
function __BreathBlow_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathBlow();
    with (_inst)
    {
        // field: active, type: Bool
        self.active = bool(buffer_read(_buffer, buffer_bool));

        // field: strength, type: Float64
        self.strength = buffer_read(_buffer, buffer_f64);

        // field: time, type: Float64
        self.time = buffer_read(_buffer, buffer_f64);

        // field: wind, type: Float64
        self.wind = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __BreathClaps_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathClaps} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathClaps_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: count, type: Int32
        if (!is_numeric(self.count)) show_error($"{_where} :: self.count expected number", true);
        buffer_write(_buffer, buffer_s32, self.count);

        // field: total, type: Int32
        if (!is_numeric(self.total)) show_error($"{_where} :: self.total expected number", true);
        buffer_write(_buffer, buffer_s32, self.total);

        // field: strength, type: Float64
        if (!is_numeric(self.strength)) show_error($"{_where} :: self.strength expected number", true);
        buffer_write(_buffer, buffer_f64, self.strength);

        // field: tempo, type: Float64
        if (!is_numeric(self.tempo)) show_error($"{_where} :: self.tempo expected number", true);
        buffer_write(_buffer, buffer_f64, self.tempo);

        // field: since, type: Float64
        if (!is_numeric(self.since)) show_error($"{_where} :: self.since expected number", true);
        buffer_write(_buffer, buffer_f64, self.since);

    }
}

/**
 * @func __BreathClaps_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathClaps}
 * @ignore
 */
function __BreathClaps_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathClaps();
    with (_inst)
    {
        // field: count, type: Int32
        self.count = buffer_read(_buffer, buffer_s32);

        // field: total, type: Int32
        self.total = buffer_read(_buffer, buffer_s32);

        // field: strength, type: Float64
        self.strength = buffer_read(_buffer, buffer_f64);

        // field: tempo, type: Float64
        self.tempo = buffer_read(_buffer, buffer_f64);

        // field: since, type: Float64
        self.since = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __BreathVoice_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathVoice} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathVoice_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: active, type: Bool
        if (!is_bool(self.active)) show_error($"{_where} :: self.active expected bool", true);
        buffer_write(_buffer, buffer_bool, self.active);

        // field: pitch, type: Float64
        if (!is_numeric(self.pitch)) show_error($"{_where} :: self.pitch expected number", true);
        buffer_write(_buffer, buffer_f64, self.pitch);

        // field: note, type: Float64
        if (!is_numeric(self.note)) show_error($"{_where} :: self.note expected number", true);
        buffer_write(_buffer, buffer_f64, self.note);

        // field: pitch_axis, type: Float64
        if (!is_numeric(self.pitch_axis)) show_error($"{_where} :: self.pitch_axis expected number", true);
        buffer_write(_buffer, buffer_f64, self.pitch_axis);

        // field: loudness, type: Float64
        if (!is_numeric(self.loudness)) show_error($"{_where} :: self.loudness expected number", true);
        buffer_write(_buffer, buffer_f64, self.loudness);

        // field: vowel, type: Int32
        if (!is_numeric(self.vowel)) show_error($"{_where} :: self.vowel expected number", true);
        buffer_write(_buffer, buffer_s32, self.vowel);

        // field: sure, type: Float64
        if (!is_numeric(self.sure)) show_error($"{_where} :: self.sure expected number", true);
        buffer_write(_buffer, buffer_f64, self.sure);

        // field: steady, type: Bool
        if (!is_bool(self.steady)) show_error($"{_where} :: self.steady expected bool", true);
        buffer_write(_buffer, buffer_bool, self.steady);

        // field: x, type: Float64
        if (!is_numeric(self.x)) show_error($"{_where} :: self.x expected number", true);
        buffer_write(_buffer, buffer_f64, self.x);

        // field: y, type: Float64
        if (!is_numeric(self.y)) show_error($"{_where} :: self.y expected number", true);
        buffer_write(_buffer, buffer_f64, self.y);

        // field: time, type: Float64
        if (!is_numeric(self.time)) show_error($"{_where} :: self.time expected number", true);
        buffer_write(_buffer, buffer_f64, self.time);

        // field: a, type: Float64
        if (!is_numeric(self.a)) show_error($"{_where} :: self.a expected number", true);
        buffer_write(_buffer, buffer_f64, self.a);

        // field: e, type: Float64
        if (!is_numeric(self.e)) show_error($"{_where} :: self.e expected number", true);
        buffer_write(_buffer, buffer_f64, self.e);

        // field: i, type: Float64
        if (!is_numeric(self.i)) show_error($"{_where} :: self.i expected number", true);
        buffer_write(_buffer, buffer_f64, self.i);

        // field: o, type: Float64
        if (!is_numeric(self.o)) show_error($"{_where} :: self.o expected number", true);
        buffer_write(_buffer, buffer_f64, self.o);

        // field: u, type: Float64
        if (!is_numeric(self.u)) show_error($"{_where} :: self.u expected number", true);
        buffer_write(_buffer, buffer_f64, self.u);

    }
}

/**
 * @func __BreathVoice_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathVoice}
 * @ignore
 */
function __BreathVoice_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathVoice();
    with (_inst)
    {
        // field: active, type: Bool
        self.active = bool(buffer_read(_buffer, buffer_bool));

        // field: pitch, type: Float64
        self.pitch = buffer_read(_buffer, buffer_f64);

        // field: note, type: Float64
        self.note = buffer_read(_buffer, buffer_f64);

        // field: pitch_axis, type: Float64
        self.pitch_axis = buffer_read(_buffer, buffer_f64);

        // field: loudness, type: Float64
        self.loudness = buffer_read(_buffer, buffer_f64);

        // field: vowel, type: Int32
        self.vowel = buffer_read(_buffer, buffer_s32);

        // field: sure, type: Float64
        self.sure = buffer_read(_buffer, buffer_f64);

        // field: steady, type: Bool
        self.steady = bool(buffer_read(_buffer, buffer_bool));

        // field: x, type: Float64
        self.x = buffer_read(_buffer, buffer_f64);

        // field: y, type: Float64
        self.y = buffer_read(_buffer, buffer_f64);

        // field: time, type: Float64
        self.time = buffer_read(_buffer, buffer_f64);

        // field: a, type: Float64
        self.a = buffer_read(_buffer, buffer_f64);

        // field: e, type: Float64
        self.e = buffer_read(_buffer, buffer_f64);

        // field: i, type: Float64
        self.i = buffer_read(_buffer, buffer_f64);

        // field: o, type: Float64
        self.o = buffer_read(_buffer, buffer_f64);

        // field: u, type: Float64
        self.u = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __BreathHand_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathHand} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathHand_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: ready, type: Bool
        if (!is_bool(self.ready)) show_error($"{_where} :: self.ready expected bool", true);
        buffer_write(_buffer, buffer_bool, self.ready);

        // field: unavailable, type: Bool
        if (!is_bool(self.unavailable)) show_error($"{_where} :: self.unavailable expected bool", true);
        buffer_write(_buffer, buffer_bool, self.unavailable);

        // field: moving, type: Bool
        if (!is_bool(self.moving)) show_error($"{_where} :: self.moving expected bool", true);
        buffer_write(_buffer, buffer_bool, self.moving);

        // field: speed, type: Float64
        if (!is_numeric(self.speed)) show_error($"{_where} :: self.speed expected number", true);
        buffer_write(_buffer, buffer_f64, self.speed);

        // field: travel, type: Float64
        if (!is_numeric(self.travel)) show_error($"{_where} :: self.travel expected number", true);
        buffer_write(_buffer, buffer_f64, self.travel);

        // field: position, type: Float64
        if (!is_numeric(self.position)) show_error($"{_where} :: self.position expected number", true);
        buffer_write(_buffer, buffer_f64, self.position);

        // field: signal, type: Float64
        if (!is_numeric(self.signal)) show_error($"{_where} :: self.signal expected number", true);
        buffer_write(_buffer, buffer_f64, self.signal);

    }
}

/**
 * @func __BreathHand_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathHand}
 * @ignore
 */
function __BreathHand_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathHand();
    with (_inst)
    {
        // field: ready, type: Bool
        self.ready = bool(buffer_read(_buffer, buffer_bool));

        // field: unavailable, type: Bool
        self.unavailable = bool(buffer_read(_buffer, buffer_bool));

        // field: moving, type: Bool
        self.moving = bool(buffer_read(_buffer, buffer_bool));

        // field: speed, type: Float64
        self.speed = buffer_read(_buffer, buffer_f64);

        // field: travel, type: Float64
        self.travel = buffer_read(_buffer, buffer_f64);

        // field: position, type: Float64
        self.position = buffer_read(_buffer, buffer_f64);

        // field: signal, type: Float64
        self.signal = buffer_read(_buffer, buffer_f64);

    }

    return _inst;
}

/**
 * @func __BreathInfo_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathInfo} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathInfo_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: running, type: Bool
        if (!is_bool(self.running)) show_error($"{_where} :: self.running expected bool", true);
        buffer_write(_buffer, buffer_bool, self.running);

        // field: source, type: Int32
        if (!is_numeric(self.source)) show_error($"{_where} :: self.source expected number", true);
        buffer_write(_buffer, buffer_s32, self.source);

        // field: device, type: String
        if (!is_string(self.device)) show_error($"{_where} :: self.device expected string", true);
        buffer_write(_buffer, buffer_u32, string_byte_length(self.device));
        buffer_write(_buffer, buffer_string, self.device);

        // field: rate, type: Int32
        if (!is_numeric(self.rate)) show_error($"{_where} :: self.rate expected number", true);
        buffer_write(_buffer, buffer_s32, self.rate);

        // field: time, type: Float64
        if (!is_numeric(self.time)) show_error($"{_where} :: self.time expected number", true);
        buffer_write(_buffer, buffer_f64, self.time);

        // field: level, type: Float64
        if (!is_numeric(self.level)) show_error($"{_where} :: self.level expected number", true);
        buffer_write(_buffer, buffer_f64, self.level);

        // field: noise, type: Float64
        if (!is_numeric(self.noise)) show_error($"{_where} :: self.noise expected number", true);
        buffer_write(_buffer, buffer_f64, self.noise);

        // field: echo, type: Float64
        if (!is_numeric(self.echo)) show_error($"{_where} :: self.echo expected number", true);
        buffer_write(_buffer, buffer_f64, self.echo);

        // field: game_sound, type: Bool
        if (!is_bool(self.game_sound)) show_error($"{_where} :: self.game_sound expected bool", true);
        buffer_write(_buffer, buffer_bool, self.game_sound);

        // field: clipping, type: Bool
        if (!is_bool(self.clipping)) show_error($"{_where} :: self.clipping expected bool", true);
        buffer_write(_buffer, buffer_bool, self.clipping);

        // field: ready, type: Bool
        if (!is_bool(self.ready)) show_error($"{_where} :: self.ready expected bool", true);
        buffer_write(_buffer, buffer_bool, self.ready);

        // field: ignoring, type: Bool
        if (!is_bool(self.ignoring)) show_error($"{_where} :: self.ignoring expected bool", true);
        buffer_write(_buffer, buffer_bool, self.ignoring);

        // field: calibrating, type: Bool
        if (!is_bool(self.calibrating)) show_error($"{_where} :: self.calibrating expected bool", true);
        buffer_write(_buffer, buffer_bool, self.calibrating);

        // field: load, type: Float64
        if (!is_numeric(self.load)) show_error($"{_where} :: self.load expected number", true);
        buffer_write(_buffer, buffer_f64, self.load);

        // field: lost, type: Int32
        if (!is_numeric(self.lost)) show_error($"{_where} :: self.lost expected number", true);
        buffer_write(_buffer, buffer_s32, self.lost);

    }
}

/**
 * @func __BreathInfo_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathInfo}
 * @ignore
 */
function __BreathInfo_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathInfo();
    with (_inst)
    {
        // field: running, type: Bool
        self.running = bool(buffer_read(_buffer, buffer_bool));

        // field: source, type: Int32
        self.source = buffer_read(_buffer, buffer_s32);

        // field: device, type: String
        buffer_read(_buffer, buffer_u32);
        self.device = buffer_read(_buffer, buffer_string);

        // field: rate, type: Int32
        self.rate = buffer_read(_buffer, buffer_s32);

        // field: time, type: Float64
        self.time = buffer_read(_buffer, buffer_f64);

        // field: level, type: Float64
        self.level = buffer_read(_buffer, buffer_f64);

        // field: noise, type: Float64
        self.noise = buffer_read(_buffer, buffer_f64);

        // field: echo, type: Float64
        self.echo = buffer_read(_buffer, buffer_f64);

        // field: game_sound, type: Bool
        self.game_sound = bool(buffer_read(_buffer, buffer_bool));

        // field: clipping, type: Bool
        self.clipping = bool(buffer_read(_buffer, buffer_bool));

        // field: ready, type: Bool
        self.ready = bool(buffer_read(_buffer, buffer_bool));

        // field: ignoring, type: Bool
        self.ignoring = bool(buffer_read(_buffer, buffer_bool));

        // field: calibrating, type: Bool
        self.calibrating = bool(buffer_read(_buffer, buffer_bool));

        // field: load, type: Float64
        self.load = buffer_read(_buffer, buffer_f64);

        // field: lost, type: Int32
        self.lost = buffer_read(_buffer, buffer_s32);

    }

    return _inst;
}

/**
 * @func __BreathSimulated_encode(_inst, _buffer, _offset, _where)
 * @param {Struct.BreathSimulated} _inst
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @param {String} _where
 * @ignore
 */
function __BreathSimulated_encode(_inst, _buffer, _offset, _where = _GMFUNCTION_)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);
    with (_inst)
    {
        // field: sound, type: enum BreathSound

        if (!is_numeric(self.sound)) show_error($"{_where} :: self.sound expected number", true);
        buffer_write(_buffer, buffer_s32, self.sound);

        // field: seconds, type: optional<Float64>
        if (is_undefined(self.seconds))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_numeric(self.seconds)) show_error($"{_where} :: self.seconds expected number", true);
            buffer_write(_buffer, buffer_f64, self.seconds);
        }

        // field: strength, type: optional<Float64>
        if (is_undefined(self.strength))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_numeric(self.strength)) show_error($"{_where} :: self.strength expected number", true);
            buffer_write(_buffer, buffer_f64, self.strength);
        }

        // field: pitch, type: optional<Float64>
        if (is_undefined(self.pitch))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_numeric(self.pitch)) show_error($"{_where} :: self.pitch expected number", true);
            buffer_write(_buffer, buffer_f64, self.pitch);
        }

        // field: vowel, type: optional<enum BreathVowel>
        if (is_undefined(self.vowel))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);

            if (!is_numeric(self.vowel)) show_error($"{_where} :: self.vowel expected number", true);
            buffer_write(_buffer, buffer_s32, self.vowel);
        }

        // field: mouth, type: optional<Float64>
        if (is_undefined(self.mouth))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_numeric(self.mouth)) show_error($"{_where} :: self.mouth expected number", true);
            buffer_write(_buffer, buffer_f64, self.mouth);
        }

        // field: speakers, type: optional<Bool>
        if (is_undefined(self.speakers))
        {
            buffer_write(_buffer, buffer_bool, false);
        }
        else
        {
            buffer_write(_buffer, buffer_bool, true);
            if (!is_bool(self.speakers)) show_error($"{_where} :: self.speakers expected bool", true);
            buffer_write(_buffer, buffer_bool, self.speakers);
        }

    }
}

/**
 * @func __BreathSimulated_decode(_buffer, _offset)
 * @param {Id.Buffer} _buffer
 * @param {Real} _offset
 * @returns {Struct.BreathSimulated}
 * @ignore
 */
function __BreathSimulated_decode(_buffer, _offset)
{
    buffer_seek(_buffer, buffer_seek_start, _offset);

    var _inst = new BreathSimulated();
    with (_inst)
    {
        // field: sound, type: enum BreathSound
        self.sound = buffer_read(_buffer, buffer_s32);

        // field: seconds, type: optional<Float64>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.seconds = buffer_read(_buffer, buffer_f64);
        }
        else
        {
            self.seconds = undefined;
        }

        // field: strength, type: optional<Float64>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.strength = buffer_read(_buffer, buffer_f64);
        }
        else
        {
            self.strength = undefined;
        }

        // field: pitch, type: optional<Float64>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.pitch = buffer_read(_buffer, buffer_f64);
        }
        else
        {
            self.pitch = undefined;
        }

        // field: vowel, type: optional<enum BreathVowel>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.vowel = buffer_read(_buffer, buffer_s32);
        }
        else
        {
            self.vowel = undefined;
        }

        // field: mouth, type: optional<Float64>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.mouth = buffer_read(_buffer, buffer_f64);
        }
        else
        {
            self.mouth = undefined;
        }

        // field: speakers, type: optional<Bool>
        if (buffer_read(_buffer, buffer_bool))
        {
            self.speakers = bool(buffer_read(_buffer, buffer_bool));
        }
        else
        {
            self.speakers = undefined;
        }

    }

    return _inst;
}

// #####################################################################
// # Functions
// #####################################################################

// Skipping function breath_get_version (no wrapper is required)


// Skipping function breath_permission (no wrapper is required)


/**
 * @param {Function} _callback
 * @returns {Real}
 */
function breath_request_permission(_callback)
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMBreath_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __breath_request_permission(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Struct.BreathOptions} _options
 * @param {Function} _callback
 * @returns {Real}
 */
function breath_start(_options, _callback)
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __dispatcher__ = __GMBreath_get_dispatcher();

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _options, type: optional<struct BreathOptions>
    if (is_undefined(_options))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (_options.__uid != 1123454995) show_error($"{_GMFUNCTION_} :: _options expected BreathOptions", true);
        __BreathOptions_encode(_options, __args_buffer__, buffer_tell(__args_buffer__), _GMFUNCTION_);
    }

    // param: _callback, type: optional<Function>
    if (is_undefined(_callback))
    {
        buffer_write(__args_buffer__, buffer_bool, false);
    }
    else
    {
        buffer_write(__args_buffer__, buffer_bool, true);
        if (!is_callable(_callback)) show_error($"{_GMFUNCTION_} :: _callback expected callable type", true);
        var _callback_handle = __ext_core_function_register(_callback, __dispatcher__);
        buffer_write(__args_buffer__, buffer_u64, _callback_handle);
    }

    var __return_value__ = __breath_start(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function breath_stop (no wrapper is required)


// Skipping function breath_is_running (no wrapper is required)


// Skipping function breath_shutdown (no wrapper is required)


// Skipping function breath_last_error (no wrapper is required)


// Skipping function breath_device_count (no wrapper is required)


// Skipping function breath_device_name (no wrapper is required)


// Skipping function breath_enable (no wrapper is required)


// Skipping function breath_is_enabled (no wrapper is required)


// Skipping function breath_set_option (no wrapper is required)


// Skipping function breath_get_option (no wrapper is required)


// Skipping function breath_axis (no wrapper is required)


/**
 * @returns {Struct.BreathBlow}
 */
function breath_get_blow()
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __breath_get_blow(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __BreathBlow_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

/**
 * @returns {Struct.BreathClaps}
 */
function breath_get_claps()
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __breath_get_claps(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __BreathClaps_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

/**
 * @returns {Struct.BreathVoice}
 */
function breath_get_voice()
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __breath_get_voice(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __BreathVoice_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

/**
 * @returns {Struct.BreathHand}
 */
function breath_get_hand()
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __breath_get_hand(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __BreathHand_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

/**
 * @returns {Struct.BreathInfo}
 */
function breath_get_info()
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __ret_buffer__ = __ext_core_get_ret_buffer();

    var __return_value__ = __breath_get_info(buffer_get_address(__ret_buffer__), buffer_get_size(__ret_buffer__));

    var __result__ = undefined;
    __result__ = __BreathInfo_decode(__ret_buffer__, buffer_tell(__ret_buffer__));
    return __result__;
}

// Skipping function breath_calibrate (no wrapper is required)


// Skipping function breath_calibrate_vowel (no wrapper is required)


// Skipping function breath_calibrate_blow (no wrapper is required)


// Skipping function breath_calibrate_cancel (no wrapper is required)


// Skipping function breath_calibration_save (no wrapper is required)


// Skipping function breath_calibration_load (no wrapper is required)


// Skipping function breath_calibration_reset (no wrapper is required)


// Skipping function breath_ignore (no wrapper is required)


// Skipping function breath_clap_pattern_add (no wrapper is required)


// Skipping function breath_clap_pattern_remove (no wrapper is required)


// Skipping function breath_clap_pattern_clear (no wrapper is required)


/**
 * @param {Id.Buffer} _samples
 * @param {Real} _offset
 * @param {Real} _count
 * @param {Real} _rate
 * @param {Real} _format
 * @returns {Real}
 */
function breath_feed(_samples, _offset, _count, _rate, _format)
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _samples, type: Buffer
    if (!buffer_exists(_samples)) show_error($"{_GMFUNCTION_} :: _samples expected Id.Buffer", true);
    __GMBreath_queue_buffer(buffer_get_address(_samples), buffer_get_size(_samples));

    // param: _offset, type: Int32
    if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _offset);

    // param: _count, type: Int32
    if (!is_numeric(_count)) show_error($"{_GMFUNCTION_} :: _count expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _count);

    // param: _rate, type: Int32
    if (!is_numeric(_rate)) show_error($"{_GMFUNCTION_} :: _rate expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _rate);

    // param: _format, type: Int32
    if (!is_numeric(_format)) show_error($"{_GMFUNCTION_} :: _format expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _format);

    var __return_value__ = __breath_feed(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Id.Buffer} _samples
 * @param {Real} _offset
 * @param {Real} _count
 * @param {Real} _rate
 * @param {Real} _format
 * @returns {Real}
 */
function breath_feed_reference(_samples, _offset, _count, _rate, _format)
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _samples, type: Buffer
    if (!buffer_exists(_samples)) show_error($"{_GMFUNCTION_} :: _samples expected Id.Buffer", true);
    __GMBreath_queue_buffer(buffer_get_address(_samples), buffer_get_size(_samples));

    // param: _offset, type: Int32
    if (!is_numeric(_offset)) show_error($"{_GMFUNCTION_} :: _offset expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _offset);

    // param: _count, type: Int32
    if (!is_numeric(_count)) show_error($"{_GMFUNCTION_} :: _count expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _count);

    // param: _rate, type: Int32
    if (!is_numeric(_rate)) show_error($"{_GMFUNCTION_} :: _rate expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _rate);

    // param: _format, type: Int32
    if (!is_numeric(_format)) show_error($"{_GMFUNCTION_} :: _format expected number", true);
    buffer_write(__args_buffer__, buffer_s32, _format);

    var __return_value__ = __breath_feed_reference(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

/**
 * @param {Struct.BreathSimulated} _sound
 * @returns {Real}
 */
function breath_simulate(_sound)
{
    var __available__ = __GMBreath_is_available();
    if (!__available__) return;

    var __args_buffer__ = __ext_core_get_args_buffer();

    // param: _sound, type: struct BreathSimulated
    if (_sound.__uid != 3039735547) show_error($"{_GMFUNCTION_} :: _sound expected BreathSimulated", true);
    __BreathSimulated_encode(_sound, __args_buffer__, buffer_tell(__args_buffer__), _GMFUNCTION_);

    var __return_value__ = __breath_simulate(buffer_get_address(__args_buffer__), buffer_tell(__args_buffer__));

    return __return_value__;
}

// Skipping function breath_simulate_room (no wrapper is required)


// Skipping function breath_simulate_run (no wrapper is required)


// Skipping function breath_pending (no wrapper is required)


/// @ignore
function __GMBreath_get_decoders()
{
    static __decoders__ = [
        __BreathOptions_decode,
        __BreathEvent_decode,
        __BreathBlow_decode,
        __BreathClaps_decode,
        __BreathVoice_decode,
        __BreathHand_decode,
        __BreathInfo_decode,
        __BreathSimulated_decode
    ];
    return __decoders__;
}
/// @ignore
function __GMBreath_get_dispatcher()
{
    static __dispatcher__ = new __GMNativeFunctionDispatcher(function(_buffer, _size) {
        // tools/patch_callbacks_web.py
        var _n = __GMBreath_invocation_handler(_buffer, _size);
        if (_n > 0 && os_browser != browser_not_a_browser)
        {
            var _b = __ext_core_get_async_buffer(); // writes "undefined" over the first byte
            buffer_set_used_size(_b, _n);
            buffer_poke(_b, 0, buffer_u8, EXT_CORE_GM_TYPE_ARRAY);
        }
        return _n;
    }, __GMBreath_get_decoders());
    return __dispatcher__;
}
/// @ignore
function __GMBreath_is_available()
{
    static __available__ = extension_exists("GMBreath");
    return __available__;
}
// #####################################################################
// # Exports
// #####################################################################

#export BreathError, BreathDetector, BreathEventType, BreathVowel, BreathAxis, BreathCalibration, BreathOption, BreathPermission, BreathSource, BreathFormat, BreathSound, BreathOptions, BreathEvent, BreathBlow, BreathClaps, BreathVoice, BreathHand, BreathInfo, BreathSimulated, breath_request_permission, breath_start, breath_get_blow, breath_get_claps, breath_get_voice, breath_get_hand, breath_get_info, breath_feed, breath_feed_reference, breath_simulate
