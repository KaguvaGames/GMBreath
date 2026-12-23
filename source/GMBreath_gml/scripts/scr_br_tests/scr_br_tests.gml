// The autotest. Made-up sounds go into the same recogniser the microphone uses, and what the extension says is compared with what
// was put in. Nothing opens a microphone, except with GMBREATH_MIC=1 (tools/linux/run_mic.sh, tools/web/run_web.sh: there it is a file)
// and with GMBREATH_HAND=1 or DEMO_HAND: then a person is asked first to allow it, blow, clap and sing, with words on the screen.
// Only numbers are kept: how many events, how strong, how soon. No sound.
// A part is a list of steps. Between two steps some frames pass, so that the events arrive.

function bt_start()
{
    global.bt_state = { passed: 0, failed: 0, lines: [], part: "", index: -1, steps: [], at: 0, frames: 0, done: false, before: 0, bad: 0, time: 0, parts: [], events: [], shared: {}, wait: undefined, limit: 3600, say: "" };
    var _p = global.bt_state.parts;
    if (bt_wants("claponly")) // GMBREATH_CLAPONLY=1: only a person clapping pairs, about a minute
    {
        array_push(_p, ["claps by a person", bt_person_claps], ["shutdown", bt_shutdown]);
        return;
    }
    array_push(_p, ["before the start", bt_before], ["options", bt_options], ["wrong arguments", bt_wrong], ["start and stop", bt_start_stop], ["blowing", bt_blowing]);
    array_push(_p, ["claps", bt_claps], ["clap patterns", bt_patterns], ["vowels", bt_vowels], ["pitch and loudness", bt_pitch], ["false alarms", bt_alarms]);
    array_push(_p, ["the game's own sound", bt_speakers], ["calibration", bt_calibration], ["ignore and switches", bt_switches], ["sonar", bt_sonar], ["feeding samples", bt_feeding]);
    array_push(_p, ["in real time", bt_live], ["GML tools", bt_tools]);
    if (bt_wants("mic")) array_push(_p, ["a microphone", bt_microphone]);
    if (DEMO_OPEN) array_push(_p, ["opening a microphone", bt_opening]);
    if (DEMO_HAND || bt_wants("hand")) array_push(_p, ["a person", bt_person]); // last: the made-up rooms before it can't leave events
    var _neighbour = asset_get_index("bt_neighbour"); // only there after tools/with_gmmicrophone.py
    if (_neighbour != -1) array_push(_p, ["beside GMMicrophone", _neighbour]);
    array_push(_p, ["shutdown", bt_shutdown]);
}

/// Call every frame until global.bt_state.done
function bt_step()
{
    var _t = global.bt_state;
    if (_t.done) return;
    _t.frames++;
    if (_t.wait != undefined)
    {
        var _w = _t.wait;
        if (!_w())
        {
            if (_t.frames < _t.limit) return;
            bt_ok(false, "this never ended");
        }
        _t.wait = undefined;
        _t.frames = 0;
    }
    if (_t.frames < 4) return;
    _t.frames = 0;
    if (_t.at < array_length(_t.steps))
    {
        var _s = _t.steps[_t.at++];
        _s();
        return;
    }
    if (_t.index >= 0) bt_log($"{_t.part}: {_t.passed + _t.failed - _t.before} checks, {_t.failed - _t.bad} failed, {(get_timer() - _t.time) div 1000} ms");
    _t.index++;
    if (_t.index >= array_length(_t.parts)) { _t.part = ""; _t.done = true; return; }
    _t.part = _t.parts[_t.index][0];
    _t.before = _t.passed + _t.failed;
    _t.bad = _t.failed;
    _t.time = get_timer();
    _t.shared = {};
    _t.at = 0;
    bt_fresh();
    _t.steps = [function() { bt_forget(); var _f = global.bt_state.parts[global.bt_state.index][1]; _f(); }];
}

/// An autotest switch: ?name=1, -name, or GMBREATH_NAME=1
function bt_wants(_name)
{
    if (os_browser == browser_not_a_browser && environment_get_variable("GMBREATH_" + string_upper(_name)) != "") return true;
    for (var _i = 0; _i <= parameter_count(); _i++) if (parameter_string(_i) == "-" + _name || string_pos(_name + "=1", parameter_string(_i)) > 0) return true;
    return false;
}
function bt_log(_line) { array_push(global.bt_state.lines, _line); show_debug_message("GBR: " + _line); }
function bt_ok(_good, _what)
{
    if (_good) { global.bt_state.passed++; return true; }
    global.bt_state.failed++;
    if (global.bt_state.failed - global.bt_state.bad <= 12) bt_log($"  FAILED {global.bt_state.part}: {_what}   [{breath_last_error()}]");
    return false;
}
function bt_same(_value, _expected, _what) { return bt_ok(_value == _expected, $"{_what}: \"{_value}\", expected \"{_expected}\""); }
function bt_near(_value, _expected, _error, _what) { return bt_ok(is_numeric(_value) && abs(_value - _expected) <= _error, $"{_what}: {_value}, expected {_expected}"); }
/// A BreathError, with words in breath_last_error when it isn't Ok
function bt_code(_code, _expected, _what) { return bt_ok(_code == _expected && (breath_last_error() != "") == (_expected != 0), $"{_what}: {_code}, expected {_expected}"); }
/// Another step of this part
function bt_then(_step) { array_push(global.bt_state.steps, _step); }
/// Every setting as it is at the start of a game
function bt_fresh()
{
    static _standard = undefined;
    breath_stop();
    if (_standard == undefined) { _standard = []; for (var _i = 0; _i <= BreathOption.InputGain; _i++) array_push(_standard, breath_get_option(_i)); }
    for (var _i = 0; _i <= BreathOption.InputGain; _i++) breath_set_option(_i, _standard[_i]);
    breath_calibration_reset();
    breath_clap_pattern_clear();
    breath_simulate_room(-70, true);
    for (var _i = 0; _i < 4; _i++) breath_enable(_i, _i != BreathDetector.Sonar);
    global.bt_state.events = [];
}
function bt_listen(_event) { _event.heard_at = current_time; array_push(global.bt_state.events, _event); }
/// A made-up room whose time passes only when the test says so
function bt_open(_options = undefined)
{
    var _o = _options ?? new BreathOptions();
    _o.source = BreathSource.Simulation;
    bt_code(breath_start(_o, bt_listen), BreathError.Ok, "start");
    bt_code(breath_simulate_run(1), BreathError.Ok, "a quiet second");
}
function bt_feed_options() { var _o = new BreathOptions(); _o.source = BreathSource.Feed; return _o; }
function bt_sound(_sound, _seconds = undefined, _strength = undefined, _pitch = undefined, _vowel = undefined, _mouth = undefined, _speakers = undefined)
{
    var _s = new BreathSimulated();
    _s.sound = _sound;
    _s.seconds = _seconds;
    _s.strength = _strength;
    _s.pitch = _pitch;
    _s.vowel = _vowel;
    _s.mouth = _mouth;
    _s.speakers = _speakers;
    bt_code(breath_simulate(_s), BreathError.Ok, "simulate");
}
/// Lets everything that waits be heard, and a second more
function bt_hear() { bt_code(breath_simulate_run(breath_pending() + 1), BreathError.Ok, "run"); }
function bt_count(_type) { var _n = 0, _e = global.bt_state.events; for (var _i = 0; _i < array_length(_e); _i++) if (_e[_i].type == _type) _n++; return _n; }
function bt_last(_type)
{
    var _e = global.bt_state.events;
    for (var _i = array_length(_e) - 1; _i >= 0; _i--) if (_e[_i].type == _type) return _e[_i];
    return { type: -1, value: -1, duration: -1, count: -1, vowel: -1, name: "no event", time: -1, age: -1 };
}
function bt_forget() { global.bt_state.events = []; }
/// How many blows, claps, voices and hands there were, for the messages
function bt_heard() { return $"{bt_count(BreathEventType.BlowStart)} blows, {bt_count(BreathEventType.Clap)} claps, {bt_count(BreathEventType.VoiceStart)} voices, {bt_count(BreathEventType.HandNear)} near, {bt_count(BreathEventType.HandAway)} away"; }

// ------------------------------------------------------------------------------------------------ start

function bt_before()
{
    bt_same(breath_get_version(), "1.0.0", "version");
    breath_shutdown();
    bt_ok(!breath_is_running(), "not running");
    bt_ok(breath_permission() >= 0 && breath_permission() <= 2, "permission");
    for (var _i = 0; _i <= BreathAxis.Level; _i++) bt_same(breath_axis(_i), 0, $"axis {_i}");
    var _b = breath_get_blow(), _c = breath_get_claps(), _v = breath_get_voice(), _h = breath_get_hand(), _n = breath_get_info();
    bt_ok(!_b.active && _b.strength == 0, "no blow");
    bt_ok(_c.count == 0 && _c.total == 0 && _c.since == -1, "no claps");
    bt_ok(!_v.active && _v.pitch == 0 && _v.vowel == BreathVowel.None, "no voice");
    bt_ok(!_h.ready && !_h.moving && _h.position == 0, "no hand");
    bt_ok(!_n.running && _n.rate == 0 && _n.device == "", "no microphone");
    bt_code(breath_calibrate(1), BreathError.NotRunning, "calibrate");
    bt_code(breath_calibrate_vowel(0, 1), BreathError.NotRunning, "calibrate_vowel");
    bt_code(breath_calibrate_blow(1), BreathError.NotRunning, "calibrate_blow");
    bt_code(breath_simulate_run(1), BreathError.NotRunning, "simulate_run");
    var _s = new BreathSimulated();
    _s.sound = BreathSound.Blow;
    bt_code(breath_simulate(_s), BreathError.NotRunning, "simulate");
    bt_code(breath_stop(), BreathError.Ok, "stop");
    bt_same(breath_calibration_save(), "", "nothing learnt");
}

function bt_options()
{
    bt_same(breath_get_option(BreathOption.SonarVolume), 0.2, "the tones' volume");
    for (var _i = 0; _i <= BreathOption.InputGain; _i++)
    {
        var _was = breath_get_option(_i);
        bt_code(breath_set_option(_i, _was), BreathError.Ok, $"option {_i} as it was");
        bt_code(breath_set_option(_i, 1000000), BreathError.InvalidArgument, $"option {_i} far too large");
        bt_code(breath_set_option(_i, -1000000), BreathError.InvalidArgument, $"option {_i} far too small");
        bt_code(breath_set_option(_i, NaN), BreathError.InvalidArgument, $"option {_i} no number");
        bt_same(breath_get_option(_i), _was, $"option {_i} did not change");
    }
    bt_code(breath_set_option(BreathOption.SonarVolume, 0.31), BreathError.InvalidArgument, "louder than is safe");
    bt_code(breath_set_option(BreathOption.Smoothing, 0.25), BreathError.Ok, "smoothing");
    bt_same(breath_get_option(BreathOption.Smoothing), 0.25, "smoothing");
    bt_code(breath_set_option(-1, 0), BreathError.InvalidArgument, "option -1");
    bt_code(breath_set_option(16, 0), BreathError.InvalidArgument, "option 16");
    bt_same(breath_get_option(99), 0, "option 99");
    for (var _i = 0; _i < 4; _i++)
    {
        bt_same(breath_is_enabled(_i), _i != BreathDetector.Sonar, $"detector {_i} at the start"); // the tones are off until the game wants them
        breath_enable(_i, false);
        bt_ok(!breath_is_enabled(_i), $"detector {_i} off");
        bt_code(breath_enable(_i, true), BreathError.Ok, $"detector {_i} on");
        bt_ok(breath_is_enabled(_i), $"detector {_i} on");
    }
    bt_code(breath_enable(4, true), BreathError.InvalidArgument, "detector 4");
    bt_ok(!breath_is_enabled(-1), "detector -1");
}

function bt_wrong()
{
    var _o = new BreathOptions();
    _o.source = 3;
    bt_code(breath_start(_o, undefined), BreathError.InvalidArgument, "source 3");
    bt_open();
    var _bad = [["sound", 14], ["seconds", 0], ["seconds", 121], ["strength", 1.1], ["strength", -0.1], ["pitch", 2001], ["mouth", 0.5], ["vowel", 5], ["vowel", -1]];
    for (var _i = 0; _i < array_length(_bad); _i++)
    {
        var _s = new BreathSimulated(), _v = _bad[_i][1];
        _s.sound = BreathSound.Sing;
        switch (_bad[_i][0]) // by name with a dot: the web build renames fields
        {
            case "sound": _s.sound = _v; break;
            case "seconds": _s.seconds = _v; break;
            case "strength": _s.strength = _v; break;
            case "pitch": _s.pitch = _v; break;
            case "mouth": _s.mouth = _v; break;
            case "vowel": _s.vowel = _v; break;
        }
        bt_code(breath_simulate(_s), BreathError.InvalidArgument, $"simulate, {_bad[_i][0]} {_v}");
    }
    bt_code(breath_simulate_run(121), BreathError.InvalidArgument, "run 121 s");
    bt_code(breath_simulate_room(-10, true), BreathError.InvalidArgument, "a room of -10 dB");
    bt_code(breath_calibrate(0), BreathError.InvalidArgument, "calibrate 0 s");
    bt_code(breath_calibrate(31), BreathError.InvalidArgument, "calibrate 31 s");
    bt_code(breath_calibrate_vowel(5, 1), BreathError.InvalidArgument, "vowel 5");
    bt_code(breath_ignore(-1), BreathError.InvalidArgument, "ignore -1 s");
    var _pats = [["", "xx"], ["a", ""], ["a", "x"], ["a", "x?x"], ["a", "..."]];
    for (var _i = 0; _i < array_length(_pats); _i++) bt_code(breath_clap_pattern_add(_pats[_i][0], _pats[_i][1]), BreathError.InvalidArgument, $"pattern \"{_pats[_i][1]}\"");
    var _texts = ["", "x", "breath1;room 1 2;", "breath1;a 1;", "breath1;blow nan;", "breath1;blow 1e999;", "breath1;a 1 2", "breath2;a 1 2;", "breath1;;", "breath1;q 1 2;"];
    for (var _i = 0; _i < array_length(_texts); _i++) bt_code(breath_calibration_load(_texts[_i]), BreathError.InvalidArgument, $"calibration \"{_texts[_i]}\"");
    var _b = buffer_create(100, buffer_fixed, 1);
    bt_code(breath_feed(_b, 0, 10, 48000, BreathFormat.Int16), BreathError.NotRunning, "feed into a simulation");
    buffer_delete(_b);
    bt_same(breath_device_name(-1), "", "microphone -1");
    bt_same(breath_device_name(100000), "", "microphone 100000");
}

function bt_start_stop()
{
    bt_open();
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Started), 1, "Started");
        bt_same(bt_last(BreathEventType.Started).name, "simulation", "its name");
        var _i = breath_get_info();
        bt_ok(_i.running && _i.source == BreathSource.Simulation && _i.rate == 48000 && _i.ready, "info");
        bt_near(_i.time, 1, 0.1, "time");
        bt_near(_i.noise, -70, 8, "the room's noise");
        bt_sound(BreathSound.Blow, 2);
        breath_simulate_run(1);
        bt_ok(breath_get_blow().active, "blowing");
        breath_stop();
        bt_ok(!breath_is_running() && !breath_get_blow().active && breath_axis(BreathAxis.Blow) == 0, "stopped");
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.BlowEnd), 1, "the blow ends when the microphone does");
        bt_same(bt_count(BreathEventType.Stopped), 1, "Stopped");
        bt_same(global.bt_state.events[array_length(global.bt_state.events) - 1].type, BreathEventType.Stopped, "Stopped is the last one");
        bt_forget();
        for (var _i = 0; _i < 20; _i++) { bt_open(); breath_stop(); }
        bt_open();
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Started), 21, "started 21 times");
        bt_same(bt_count(BreathEventType.Stopped), 20, "stopped 20 times");
        // without somebody who listens
        var _o = new BreathOptions();
        _o.source = BreathSource.Simulation;
        _o.blow = false;
        bt_code(breath_start(_o, undefined), BreathError.Ok, "no callback");
        bt_ok(!breath_is_enabled(BreathDetector.Blow) && breath_is_enabled(BreathDetector.Clap), "options of breath_start");
        bt_code(breath_start(bt_feed_options(), undefined), BreathError.Ok, "feed");
        bt_same(breath_get_info().device, "feed", "the source");
    });
}

// ------------------------------------------------------------------------------------------------ what is heard

function bt_blowing()
{
    bt_open();
    var _all = [0.35, 0.5, 0.7, 0.85, 1];
    global.bt_state.shared.before = -1;
    for (var _i = 0; _i < array_length(_all); _i++)
    {
        bt_then(method({ force: _all[_i] }, function()
        {
            bt_forget();
            bt_sound(BreathSound.Blow, 1, force);
            breath_simulate_run(0.8);
            var _b = breath_get_blow(), _s = global.bt_state.shared;
            bt_ok(_b.active && _b.time > 0.4 && _b.time < 0.9, $"blowing {force}, for {_b.time} s");
            bt_ok(_b.strength > _s.before || _b.strength > 0.99, $"stronger than before: {_b.strength}");
            bt_near(breath_axis(BreathAxis.Blow), _b.strength, 0.0001, "axis");
            _s.before = _b.strength;
            breath_simulate_run(1.2);
            bt_ok(!breath_get_blow().active && breath_axis(BreathAxis.Blow) < 0.05, "no longer");
        }));
        bt_then(method({ force: _all[_i] }, function()
        {
            bt_ok(bt_count(BreathEventType.BlowStart) == 1 && bt_count(BreathEventType.BlowEnd) == 1, $"one blow of {force}: {bt_heard()}");
            bt_near(bt_last(BreathEventType.BlowEnd).duration, 1, 0.25, "how long");
            bt_ok(bt_count(BreathEventType.Clap) == 0 && bt_count(BreathEventType.VoiceStart) == 0, $"nothing else: {bt_heard()}");
            bt_ok(bt_last(BreathEventType.BlowEnd).time > bt_last(BreathEventType.BlowStart).time && bt_last(BreathEventType.BlowStart).age >= 0, "time and age");
        }));
    }
    bt_then(function() { bt_forget(); for (var _i = 0; _i < 5; _i++) { bt_sound(BreathSound.Blow, 0.35, 0.7); bt_sound(BreathSound.Quiet, 0.4); } bt_hear(); });
    bt_then(function() { bt_same(bt_count(BreathEventType.BlowStart), 5, "five puffs"); });
}

function bt_claps()
{
    breath_set_option(BreathOption.ClapGap, 0.9);
    bt_open();
    bt_then(function() { bt_forget(); bt_sound(BreathSound.Clap); bt_hear(); });
    bt_then(function()
    {
        bt_ok(bt_count(BreathEventType.Clap) == 1 && bt_count(BreathEventType.ClapsEnd) == 1 && bt_last(BreathEventType.ClapsEnd).count == 1, $"a single clap: {bt_heard()}");
        bt_ok(bt_last(BreathEventType.Clap).age < 0.12, $"how late the event is: {bt_last(BreathEventType.Clap).age} s");
        var _c = breath_get_claps();
        bt_ok(_c.total == 1 && _c.strength > 0.2 && _c.since > 0.8 && _c.since < 1.2 && _c.tempo == 0, $"state: {_c}");
        bt_forget(); bt_sound(BreathSound.Clap, 0.5, 0.8, 200); bt_hear();
    });
    bt_then(function()
    {
        bt_same(bt_last(BreathEventType.ClapsEnd).count, 2, "a double clap");
        bt_near(bt_last(BreathEventType.ClapsEnd).value, 200, 8, "its tempo");
    });
    var _tempos = [90, 150, 300];
    for (var _i = 0; _i < 3; _i++)
    {
        bt_then(method({ tempo: _tempos[_i] }, function() { bt_forget(); bt_sound(BreathSound.Clap, 7.5 * 60 / tempo, 0.8, tempo); bt_hear(); }));
        bt_then(method({ tempo: _tempos[_i] }, function()
        {
            var _e = bt_last(BreathEventType.ClapsEnd);
            bt_same(_e.count, 8, $"eight claps at {tempo}");
            bt_near(_e.value, tempo, tempo * 0.04, "tempo");
        }));
    }
}

function bt_patterns()
{
    bt_code(breath_clap_pattern_add("double", "xx"), BreathError.Ok, "xx");
    bt_code(breath_clap_pattern_add("rock", "x.x.xxx"), BreathError.Ok, "x.x.xxx");
    bt_code(breath_clap_pattern_add("même 日本", "xxxx"), BreathError.Ok, "a name in other letters");
    bt_open();
    var _speeds = [0.14, 0.2, 0.26];
    for (var _i = 0; _i < 3; _i++)
    {
        bt_then(method({ gap: _speeds[_i] }, function()
        {
            bt_forget();
            var _gaps = [2, 2, 1, 1, 0];
            for (var _k = 0; _k < 5; _k++) { bt_sound(BreathSound.Clap, undefined, 0.8); if (_gaps[_k] > 0) bt_sound(BreathSound.Quiet, _gaps[_k] * gap - 0.07); }
            bt_hear();
        }));
        bt_then(method({ gap: _speeds[_i] }, function()
        {
            bt_same(bt_count(BreathEventType.ClapPattern), 1, $"one pattern, {gap} s a step");
            bt_same(bt_last(BreathEventType.ClapPattern).name, "rock", "its name");
            bt_near(bt_last(BreathEventType.ClapPattern).value, 60 / gap, 60 / gap * 0.06, "steps a minute");
        }));
    }
    bt_then(function() { bt_forget(); bt_sound(BreathSound.Clap, 1.2, 0.8, 180); bt_hear(); });
    bt_then(function()
    {
        bt_same(bt_last(BreathEventType.ClapPattern).name, "même 日本", "four even claps");
        bt_ok(breath_clap_pattern_remove("double") && !breath_clap_pattern_remove("double"), "remove");
        bt_forget(); bt_sound(BreathSound.Clap, 0.5, 0.8, 200); bt_hear();
    });
    bt_then(function()
    {
        bt_ok(bt_count(BreathEventType.ClapPattern) == 0 && bt_last(BreathEventType.ClapsEnd).count == 2, "a pattern that is gone");
    });
}

function bt_vowels()
{
    bt_open();
    global.bt_state.shared.good = 0;
    for (var _m = 0; _m < 3; _m++) for (var _v = 0; _v < 5; _v++)
    {
        var _with = { size: [1, 1.17, 1.3][_m], hz: [120, 200, 240][_m], letter: _v };
        bt_then(method(_with, function()
        {
            bt_forget();
            bt_sound(BreathSound.Sing, 1.1, 0.6, hz, letter, size);
            breath_simulate_run(0.9);
            var _v = breath_get_voice();
            bt_ok(_v.active && _v.time > 0.5, $"voice of {breath_vowel_name(letter)}");
            bt_near(_v.pitch, hz, hz * 0.03, "pitch");
            bt_near(_v.note, 69 + 12 * log2(hz / 440), 0.6, "note");
            bt_near(_v.a + _v.e + _v.i + _v.o + _v.u, 1, 0.01, "shares");
            bt_ok(abs(_v.x - breath_axis(BreathAxis.VowelX)) < 0.0001 && abs(_v.y - breath_axis(BreathAxis.VowelY)) < 0.0001, "axes");
            if (_v.vowel == letter) global.bt_state.shared.good++;
            breath_simulate_run(1.2);
        }));
        bt_then(function()
        {
            bt_ok(bt_count(BreathEventType.VoiceStart) == 1 && bt_count(BreathEventType.VoiceEnd) == 1 && bt_count(BreathEventType.Vowel) >= 1, $"one voice, a vowel: {bt_heard()}");
            bt_ok(bt_count(BreathEventType.BlowStart) + bt_count(BreathEventType.Clap) == 0, $"nothing else: {bt_heard()}");
        });
    }
    bt_then(function()
    {
        bt_log($"  vowels found without showing them first: {global.bt_state.shared.good} of 15");
        bt_ok(global.bt_state.shared.good >= 12, "12 of 15 vowels");
        bt_ok(abs(breath_axis(BreathAxis.VowelX)) < 0.01 && abs(breath_axis(BreathAxis.VowelY)) < 0.01, "in silence the axes are in the middle");
    });
    // where they are: i right and up, u left and up, a down
    bt_then(function()
    {
        var _x = [0, 0, 0], _y = [0, 0, 0], _all = [BreathVowel.I, BreathVowel.U, BreathVowel.A];
        for (var _i = 0; _i < 3; _i++)
        {
            bt_sound(BreathSound.Sing, 1, 0.6, 120, _all[_i]);
            breath_simulate_run(0.9);
            _x[_i] = breath_axis(BreathAxis.VowelX);
            _y[_i] = breath_axis(BreathAxis.VowelY);
            breath_simulate_run(1);
        }
        bt_ok(_x[0] > 0.5 && _x[1] < -0.5 && abs(_x[2]) < 0.5, $"x of i, u, a: {_x}");
        bt_ok(_y[0] < -0.5 && _y[1] < -0.5 && _y[2] > 0.5, $"y of i, u, a: {_y}");
    });
}

function bt_pitch()
{
    breath_set_option(BreathOption.PitchCenter, 200);
    breath_set_option(BreathOption.PitchRange, 12);
    bt_open();
    bt_then(function()
    {
        var _hz = [100, 141.42, 200, 282.84, 400], _axis = [-1, -0.5, 0, 0.5, 1];
        for (var _i = 0; _i < 5; _i++)
        {
            bt_sound(BreathSound.Sing, 1, 0.6, _hz[_i]);
            breath_simulate_run(0.9);
            bt_near(breath_axis(BreathAxis.Pitch), _axis[_i], 0.08, $"pitch axis at {_hz[_i]} Hz");
            breath_simulate_run(1);
        }
        var _loud = [0, 0, 0];
        for (var _i = 0; _i < 3; _i++)
        {
            bt_sound(BreathSound.Sing, 1, 0.15 + 0.25 * _i, 150);
            breath_simulate_run(0.9);
            _loud[_i] = breath_axis(BreathAxis.Loudness);
            breath_simulate_run(1.5);
        }
        bt_ok(_loud[0] > 0 && _loud[1] > _loud[0] + 0.1 && _loud[2] > _loud[1] + 0.1, $"loudness: {_loud}");
        bt_near(breath_axis(BreathAxis.Loudness), 0, 0.01, "and silence");
    });
}

function bt_alarms()
{
    bt_open();
    var _all = [["talk, a man", BreathSound.Talk, 20, 0.6, 1], ["loud talk, a woman", BreathSound.Talk, 20, 0.95, 1.17], ["talk, a child", BreathSound.Talk, 20, 0.6, 1.35], ["wind", BreathSound.Wind, 15, 0.7, 1],
        ["strong wind", BreathSound.Wind, 15, 0.95, 1], ["music in the room", BreathSound.Music, 20, 0.6, 1], ["shh", BreathSound.Shh, 2, 0.8, 1], ["knocks", BreathSound.Knock, 4, 0.8, 1], ["keys", BreathSound.Click, 8, 0.8, 1], ["nothing", BreathSound.Quiet, 20, 0.5, 1]];
    for (var _i = 0; _i < array_length(_all); _i++)
    {
        bt_then(method({ what: _all[_i] }, function() { bt_forget(); bt_sound(what[1], what[2], what[3], undefined, undefined, what[4]); bt_hear(); }));
        bt_then(method({ what: _all[_i] }, function()
        {
            bt_ok(bt_count(BreathEventType.BlowStart) + bt_count(BreathEventType.Clap) == 0, $"{what[0]}: {bt_heard()}");
            if (what[1] == BreathSound.Wind || what[1] == BreathSound.Quiet) bt_same(bt_count(BreathEventType.VoiceStart), 0, $"{what[0]}, voices");
        }));
    }
    bt_then(function() { bt_forget(); bt_sound(BreathSound.Blow, 1, 0.8); bt_sound(BreathSound.Quiet, 0.5); bt_sound(BreathSound.Clap); bt_hear(); });
    bt_then(function() { bt_ok(bt_count(BreathEventType.BlowStart) == 1 && bt_count(BreathEventType.Clap) == 1, $"after all that the player is heard: {bt_heard()}"); });
}

function bt_speakers()
{
    bt_open();
    bt_then(function() { bt_ok(breath_get_info().game_sound, "it knows what the speakers play"); bt_sound(BreathSound.Music, 8, 0.8, undefined, undefined, undefined, true); bt_hear(); });
    var _all = [BreathSound.Music, BreathSound.Clap, BreathSound.Blow];
    for (var _i = 0; _i < 3; _i++)
    {
        bt_then(method({ noise: _all[_i] }, function() { bt_forget(); bt_sound(noise, 8, 0.8, undefined, undefined, undefined, true); breath_simulate_run(6); if (noise == BreathSound.Music) bt_ok(breath_get_info().echo > -100, $"the echo is measured: {breath_get_info().echo}"); bt_hear(); }));
        bt_then(method({ noise: _all[_i] }, function() { bt_ok(bt_count(BreathEventType.BlowStart) + bt_count(BreathEventType.Clap) == 0, $"sound {noise} from the speakers: {bt_heard()}"); }));
    }
    bt_then(function() { bt_forget(); bt_sound(BreathSound.Clap, 1.5, 0.8, 150); bt_hear(); });
    bt_then(function() { bt_ok(bt_count(BreathEventType.Clap) >= 3, $"the same from the player: {bt_heard()}"); });
}

// ------------------------------------------------------------------------------------------------ calibration

function bt_calibration()
{
    breath_simulate_room(-55, true);
    bt_open();
    bt_then(function()
    {
        bt_code(breath_calibrate(2), BreathError.Ok, "calibrate");
        bt_code(breath_calibrate(2), BreathError.Busy, "two at once");
        bt_ok(breath_get_info().calibrating, "calibrating");
        breath_simulate_run(2.5);
        bt_ok(!breath_get_info().calibrating, "done");
    });
    bt_then(function()
    {
        var _e = bt_last(BreathEventType.Calibrated);
        bt_ok(_e.value == 1 && _e.count == BreathCalibration.Room, $"the room is learnt: {_e}");
        bt_code(breath_calibrate_blow(2), BreathError.Ok, "calibrate_blow");
        bt_sound(BreathSound.Blow, 2, 0.6);
        bt_hear();
    });
    bt_then(function()
    {
        var _e = bt_last(BreathEventType.Calibrated);
        bt_ok(_e.value == 1 && _e.count == BreathCalibration.Blow, $"the blow is learnt: {_e}");
        bt_sound(BreathSound.Blow, 1.5, 0.6);
        breath_simulate_run(1.2);
        bt_ok(breath_axis(BreathAxis.Blow) > 0.75, $"that is full strength now: {breath_axis(BreathAxis.Blow)}");
        bt_hear();
    });
    for (var _v = 0; _v < 5; _v++)
    {
        bt_then(method({ letter: _v }, function() { bt_forget(); bt_code(breath_calibrate_vowel(letter, 0.8), BreathError.Ok, "calibrate_vowel"); bt_sound(BreathSound.Sing, 1.4, 0.7, 210, letter, 1.17); bt_hear(); }));
        bt_then(method({ letter: _v }, function() { var _e = bt_last(BreathEventType.Calibrated); bt_ok(_e.value == 1 && _e.count == BreathCalibration.Vowel && _e.vowel == letter, $"vowel {letter} is learnt: {_e}"); }));
    }
    bt_then(function()
    {
        var _text = breath_calibration_save();
        bt_ok(string_pos("breath1;room ", _text) == 1 && string_pos(";u ", _text) > 0, $"as text: {_text}");
        bt_code(breath_calibration_reset(), BreathError.Ok, "reset");
        bt_same(breath_calibration_save(), "", "reset");
        bt_code(breath_calibration_load(_text), BreathError.Ok, "load");
        bt_same(breath_calibration_save(), _text, "the same text again");
        for (var _v = 0; _v < 5; _v++)
        {
            bt_sound(BreathSound.Sing, 1, 0.7, 230, _v, 1.17);
            breath_simulate_run(0.9);
            bt_same(breath_get_voice().vowel, _v, "the player's own vowel");
            breath_simulate_run(1);
        }
        bt_ok(breath_calibration_save_file("gmbreath_autotest_cal.txt"), "into a file");
        breath_calibration_reset();
        bt_ok(!breath_calibration_save_file("gmbreath_autotest_none.txt"), "nothing to keep");
        bt_ok(breath_calibration_load_file("gmbreath_autotest_cal.txt") && breath_calibration_save() == _text, "and back");
        bt_ok(!breath_calibration_load_file("gmbreath_autotest_none.txt"), "no file");
        bt_forget();
        breath_calibrate_vowel(0, 0.5);
        breath_simulate_run(8);
    });
    bt_then(function()
    {
        bt_ok(bt_last(BreathEventType.Calibrated).value == 0 && bt_last(BreathEventType.Calibrated).name != "", $"nobody sang: {bt_last(BreathEventType.Calibrated).name}");
        bt_forget();
        breath_calibrate(5);
        bt_code(breath_calibrate_cancel(), BreathError.Ok, "cancel");
        bt_ok(!breath_get_info().calibrating, "cancelled");
        breath_simulate_run(0.1);
    });
}

function bt_switches()
{
    bt_open();
    bt_then(function()
    {
        bt_forget();
        bt_code(breath_ignore(1.5), BreathError.Ok, "ignore");
        bt_sound(BreathSound.Clap, 1.2, 0.8, 200);
        breath_simulate_run(0.5);
        bt_ok(breath_get_info().ignoring, "ignoring");
        bt_hear();
    });
    bt_then(function() { bt_same(bt_count(BreathEventType.Clap), 0, "not heard"); bt_sound(BreathSound.Clap); bt_hear(); });
    bt_then(function() { bt_same(bt_count(BreathEventType.Clap), 1, "heard again"); bt_forget(); breath_ignore(60); breath_ignore(0); breath_simulate_run(0.3); bt_sound(BreathSound.Clap); bt_hear(); });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Clap), 1, "ignore(0)");
        for (var _i = 0; _i < 3; _i++) breath_enable(_i, false);
        breath_simulate_run(0.1);
    });
    bt_then(function()
    {
        bt_forget();
        bt_sound(BreathSound.Clap); bt_sound(BreathSound.Blow, 1, 0.8); bt_sound(BreathSound.Sing, 1);
        bt_hear();
    });
    bt_then(function() { bt_same(array_length(global.bt_state.events), 0, "everything switched off"); });
}

// ------------------------------------------------------------------------------------------------ sonar

function bt_sonar()
{
    var _o = new BreathOptions();
    _o.sonar = true;
    bt_open(_o);
    breath_simulate_run(2.5);
    bt_then(function()
    {
        bt_ok(bt_count(BreathEventType.SonarReady) == 1 && bt_count(BreathEventType.SonarUnavailable) == 0, "the tones are heard");
        bt_ok(breath_get_hand().ready && breath_get_hand().signal > 26, $"signal {breath_get_hand().signal} dB");
    });
    var _speeds = [0.4, 0.7, 1.2];
    for (var _i = 0; _i < 3; _i++)
    {
        bt_then(method({ long: _speeds[_i] }, function()
        {
            bt_forget();
            bt_sound(BreathSound.HandNear, long);
            breath_simulate_run(long * 0.75);
            var _h = breath_get_hand();
            bt_ok(_h.moving && _h.speed > 5 && breath_axis(BreathAxis.Hand) > 0.1, $"a hand comes: {_h}");
            bt_hear();
        }));
        bt_then(method({ long: _speeds[_i] }, function()
        {
            bt_ok(bt_count(BreathEventType.HandNear) == 1 && bt_count(BreathEventType.HandAway) == 0, $"near in {long} s: {bt_heard()}");
            bt_forget();
            bt_sound(BreathSound.HandAway, long);
            var _fast = 0;
            repeat (ceil(long / 0.05)) { breath_simulate_run(0.05); _fast = min(_fast, breath_get_hand().speed); }
            bt_ok(_fast < -8, $"it goes: {_fast} cm/s");
            bt_hear();
        }));
        bt_then(method({ long: _speeds[_i] }, function()
        {
            bt_ok(bt_count(BreathEventType.HandNear) == 0 && bt_count(BreathEventType.HandAway) == 1, $"away in {long} s: {bt_heard()}");
            breath_simulate_run(6);
            bt_near(breath_axis(BreathAxis.Hand), 0, 0.15, "the slider goes back to the middle");
        }));
    }
    bt_then(function() { bt_forget(); bt_sound(BreathSound.Talk, 10, 0.8); bt_sound(BreathSound.Clap, 4, 0.9, 150); bt_sound(BreathSound.Music, 10, 0.8); bt_sound(BreathSound.Quiet, 1); bt_sound(BreathSound.Blow, 2, 0.9); bt_hear(); });
    bt_then(function()
    {
        bt_ok(bt_count(BreathEventType.HandNear) + bt_count(BreathEventType.HandAway) == 0, $"no hand in other sounds: {bt_heard()}");
        bt_ok(bt_count(BreathEventType.Clap) >= 8 && bt_count(BreathEventType.BlowStart) == 1, $"and they are heard beside the tones: {bt_heard()}");
        breath_simulate_room(-70, false); // headphones
        breath_stop();
    });
    bt_then(function()
    {
        bt_forget();
        bt_open();
        bt_ok(breath_is_enabled(BreathDetector.Sonar), "still on");
        breath_simulate_run(3);
    });
    bt_then(function()
    {
        bt_ok(bt_count(BreathEventType.SonarUnavailable) == 1 && bt_count(BreathEventType.SonarReady) == 0 && bt_last(BreathEventType.SonarUnavailable).name != "", $"a device that can't: {bt_last(BreathEventType.SonarUnavailable).name}");
        bt_ok(breath_get_hand().unavailable && !breath_get_hand().ready, "state");
    });
}

// ------------------------------------------------------------------------------------------------ samples of the game

/// A buffer of 3 seconds: a buzz of 220 Hz with the resonances of an "a", silence, and a burst that fades like a clap
function bt_samples(_rate, _format, _gain = 0.2)
{
    var _n = _rate * 3, _size = _format == BreathFormat.Int16 ? 2 : 4, _b = buffer_create(_n * _size, buffer_fixed, 1), _seed = 1;
    for (var _i = 0; _i < _n; _i++)
    {
        var _t = _i / _rate, _v = 0;
        _seed = (_seed * 75 + 74) mod 65537;
        var _noise = _seed / 32768 - 1;
        if (_t > 0.5 && _t < 1.5) { var _a = _t * 220 * 2 * pi; _v = _gain * min(1, (_t - 0.5) * 20, (1.5 - _t) * 20) * (sin(_a) + 0.7 * sin(_a * 2) + 0.8 * sin(_a * 3) + 0.3 * sin(_a * 4) + 0.4 * sin(_a * 5) + 0.3 * sin(_a * 6)); }
        else if (_t >= 2.2 && _t < 2.26) _v = _noise * 0.8 * exp(-(_t - 2.2) * 150);
        _v = clamp(_v + _noise * 0.0003, -1, 1);
        if (_size == 2) buffer_write(_b, buffer_s16, round(_v * 32767)); else buffer_write(_b, buffer_f32, _v);
    }
    return _b;
}

function bt_feeding()
{
    var _all = [[48000, BreathFormat.Int16], [44100, BreathFormat.Float32], [16000, BreathFormat.Int16]];
    for (var _i = 0; _i < 3; _i++)
    {
        bt_then(method({ rate: _all[_i][0], kind: _all[_i][1] }, function()
        {
            bt_code(breath_start(bt_feed_options(), bt_listen), BreathError.Ok, "start");
            bt_forget();
            var _b = bt_samples(rate, kind), _size = kind == BreathFormat.Int16 ? 2 : 4, _n = rate * 3;
            if (rate == 48000)
            {
                bt_code(breath_feed(_b, 0, _n + 1, rate, kind), BreathError.InvalidArgument, "one sample too many");
                bt_code(breath_feed(_b, 2, _n, rate, kind), BreathError.InvalidArgument, "past the end");
                bt_code(breath_feed(_b, -2, 10, rate, kind), BreathError.InvalidArgument, "offset -2");
                bt_code(breath_feed(_b, 0, -1, rate, kind), BreathError.InvalidArgument, "count -1");
                bt_code(breath_feed(_b, 0, 10, 7999, kind), BreathError.InvalidArgument, "rate 7999");
                bt_code(breath_feed(_b, 0, 10, rate, 2), BreathError.InvalidArgument, "format 2");
                bt_same(breath_feed(_b, 0, 0, rate, kind), 0, "nothing");
            }
            // in pieces, as they come from a microphone
            var _taken = 0;
            for (var _at = 0; _at < _n; _at += 700) _taken += breath_feed(_b, _at * _size, min(700, _n - _at), rate, kind);
            bt_same(_taken, _n, "samples taken");
            buffer_delete(_b);
            global.bt_state.wait = function() { return breath_pending() == 0; };
        }));
        bt_then(method({ rate: _all[_i][0] }, function()
        {
            bt_near(breath_get_info().time, 3, 0.05, $"all of it was heard, {rate}");
            bt_same(bt_count(BreathEventType.VoiceStart), 1, $"a voice at {rate}");
            bt_near(bt_last(BreathEventType.VoiceStart).value, 220, 8, "its pitch");
            if (rate > 16000) bt_same(bt_count(BreathEventType.Clap), 1, $"a clap at {rate}");
            bt_same(breath_get_info().lost, 0, "no sample lost");
            bt_ok(!breath_get_info().game_sound, "nobody told it what the speakers play");
        }));
    }
    // the same samples on the speakers and, 40 ms later and quieter, in the microphone
    bt_then(function()
    {
        breath_start(bt_feed_options(), bt_listen);
        var _loud = bt_samples(48000, BreathFormat.Float32, 0.2), _echo = buffer_create(48000 * 12, buffer_fixed, 1);
        for (var _i = 0; _i < 48000 * 3; _i++) buffer_poke(_echo, _i * 4, buffer_f32, _i < 1920 ? 0 : buffer_peek(_loud, (_i - 1920) * 4, buffer_f32) * 0.1);
        for (var _round = 0; _round < 4; _round++)
        {
            bt_same(breath_feed_reference(_loud, 0, 48000 * 3, 48000, BreathFormat.Float32), 48000 * 3, "reference");
            bt_same(breath_feed(_echo, 0, 48000 * 3, 48000, BreathFormat.Float32), 48000 * 3, "microphone");
        }
        buffer_delete(_loud);
        buffer_delete(_echo);
        global.bt_state.wait = function() { return breath_pending() == 0; };
    });
    bt_then(function()
    {
        bt_ok(breath_get_info().game_sound, "it knows what the speakers play");
        var _e = global.bt_state.events, _late = 0;
        for (var _i = 0; _i < array_length(_e); _i++) if (_e[_i].time > 6 && (_e[_i].type == BreathEventType.Clap || _e[_i].type == BreathEventType.VoiceStart)) _late++;
        bt_same(_late, 0, "once it knows the echo, the game's own sound is none of the player's");
    });
}

// ------------------------------------------------------------------------------------------------ the rest

function bt_live()
{
    var _o = new BreathOptions();
    _o.source = BreathSource.Simulation;
    breath_start(_o, bt_listen);
    global.bt_state.shared.since = current_time;
    bt_then(function()
    {
        bt_sound(BreathSound.Quiet, 0.6);
        bt_sound(BreathSound.Blow, 0.8, 0.7);
        global.bt_state.wait = function() { return bt_count(BreathEventType.BlowEnd) > 0; };
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.BlowStart), 1, "a blow in real time");
        var _i = breath_get_info(), _passed = (current_time - global.bt_state.shared.since) / 1000;
        bt_near(_i.time, _passed, 0.35, "the made-up room's clock");
    });
}

function bt_tools()
{
    bt_same(breath_vowel_name(BreathVowel.A) + breath_vowel_name(BreathVowel.U) + breath_vowel_name(BreathVowel.None) + breath_vowel_name(7), "au", "names of vowels");
}

/// What a microphone gives: a file that says quiet, blow, two claps, a sung "a", over and over (tests/core_test tape)
function bt_microphone()
{
    global.bt_state.shared.answer = undefined;
    bt_code(breath_request_permission(function(_granted) { global.bt_state.shared.answer = _granted; }), BreathError.Ok, "request_permission");
    global.bt_state.wait = function() { return global.bt_state.shared.answer != undefined; };
    bt_then(function()
    {
        bt_same(global.bt_state.shared.answer, true, "allowed");
        bt_same(breath_permission(), BreathPermission.Granted, "permission");
        var _n = breath_device_count();
        for (var _i = 0; _i < _n; _i++) bt_log($"  microphone {_i}: {breath_device_name(_i)}");
        bt_ok(_n > 0, "there is a microphone");
        var _o = new BreathOptions();
        _o.sonar = bt_wants("sonar");
        bt_code(breath_start(_o, bt_listen), BreathError.Ok, "start");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Started) + bt_count(BreathEventType.Failed) > 0; };
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Failed), 0, $"opened ({bt_last(BreathEventType.Failed).name})");
        global.bt_state.shared.until = current_time + 24000;
        global.bt_state.wait = function() { return current_time > global.bt_state.shared.until; };
    });
    bt_then(function()
    {
        var _i = breath_get_info();
        bt_log($"  {_i.device}, {_i.rate} Hz, game_sound {_i.game_sound}, load {_i.load}, lost {_i.lost}: {bt_heard()}");
        bt_near(_i.time, 24, 2.5, "the sound comes as fast as the time");
        var _rounds = _i.time / 6; // a round of the file is 6 s
        bt_near(bt_count(BreathEventType.BlowStart), _rounds, 1.3, "a blow each round");
        bt_near(bt_count(BreathEventType.Clap), _rounds * 2, 2.5, "two claps each round");
        bt_near(bt_count(BreathEventType.VoiceStart), _rounds, 1.3, "a voice each round");
        bt_same(bt_last(BreathEventType.Vowel).vowel, BreathVowel.A, "an a");
        if (bt_wants("sonar")) bt_log($"  sonar: ready {bt_count(BreathEventType.SonarReady)}, unavailable {bt_count(BreathEventType.SonarUnavailable)}, signal {breath_get_hand().signal}");
        bt_code(breath_stop(), BreathError.Ok, "stop");
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Stopped), 1, "Stopped");
        bt_forget();
        var _o = new BreathOptions();
        _o.device = "no such microphone";
        breath_start(_o, bt_listen);
        global.bt_state.wait = function() { return bt_count(BreathEventType.Failed) > 0; };
    });
    bt_then(function() { bt_ok(string_pos("no such microphone", bt_last(BreathEventType.Failed).name) > 0 && !breath_is_running(), $"a name that is not there: {bt_last(BreathEventType.Failed).name}"); });
}

/// Only that it opens and gives sound, or says why not: for the Android emulator, whose microphone hears nothing
function bt_opening()
{
    global.bt_state.shared.answer = undefined;
    breath_request_permission(function(_granted) { global.bt_state.shared.answer = _granted; });
    global.bt_state.wait = function() { return global.bt_state.shared.answer != undefined; };
    bt_then(function()
    {
        bt_same(global.bt_state.shared.answer, true, "allowed");
        bt_same(breath_permission(), BreathPermission.Granted, "permission");
        for (var _i = 0, _n = breath_device_count(); _i < _n; _i++) bt_log($"  microphone {_i}: {breath_device_name(_i)}");
        bt_code(breath_start(undefined, bt_listen), BreathError.Ok, "start");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Started) + bt_count(BreathEventType.Failed) > 0; };
    });
    bt_then(function()
    {
        bt_same(bt_count(BreathEventType.Started), 1, $"Started ({bt_last(BreathEventType.Failed).name})");
        global.bt_state.shared.until = current_time + 4000;
        global.bt_state.wait = function() { return current_time > global.bt_state.shared.until; };
    });
    bt_then(function()
    {
        var _i = breath_get_info();
        bt_log($"  {_i.device}, {_i.rate} Hz, {_i.time} s in 4, level {_i.level}, lost {_i.lost}");
        bt_near(_i.time, 4, 1, "the sound comes as fast as the time");
        breath_stop();
    });
    bt_then(function() { bt_same(bt_count(BreathEventType.Stopped), 1, "Stopped"); });
}

/// A person and a real microphone. Each thing the person is asked to do has 45 s; the permission question has 3 minutes
function bt_person()
{
    var _s = global.bt_state.shared;
    global.bt_state.limit = 60 * 200;
    _s.answer = undefined;
    _s.since = current_time;
    global.bt_state.say = "The phone asks for the microphone: please answer it";
    bt_log($"  permission before asking: {breath_permission()}");
    breath_request_permission(function(_granted) { global.bt_state.shared.answer = _granted; });
    global.bt_state.wait = function() { return global.bt_state.shared.answer != undefined || current_time - global.bt_state.shared.since > 180000; };
    bt_then(function()
    {
        var _s = global.bt_state.shared;
        var _said = _s.answer == undefined ? "none in 3 minutes" : string(_s.answer);
        bt_log($"  answer: {_said} after {round((current_time - _s.since) / 1000)} s, permission {breath_permission()}");
        _s.allowed = _s.answer == true;
        if (!_s.allowed)
        {
            global.bt_state.say = "No microphone: checking that the game goes on";
            bt_same(breath_start(undefined, bt_listen), BreathError.Ok, "start without permission is accepted (it fails later, with an event)");
            global.bt_state.wait = function() { return bt_count(BreathEventType.Failed) > 0 || bt_count(BreathEventType.Started) > 0; };
            return;
        }
        bt_code(breath_start(undefined, bt_listen), BreathError.Ok, "start");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Failed) + bt_count(BreathEventType.Started) > 0; };
    });
    bt_then(function()
    {
        var _s = global.bt_state.shared;
        if (!_s.allowed)
        {
            bt_ok(bt_count(BreathEventType.Failed) == 1 && !breath_is_running(), $"without permission: Failed and not running ({bt_last(BreathEventType.Failed).name})");
            bt_ok(false, "the person allowed the microphone");
            global.bt_state.say = "";
            global.bt_state.steps = [];
            return;
        }
        bt_same(bt_count(BreathEventType.Failed), 0, $"opened ({bt_last(BreathEventType.Failed).name})");
        bt_log($"  microphone: {breath_get_info().device}, {breath_get_info().rate} Hz");
        global.bt_state.say = "Please be quiet for a moment";
        bt_code(breath_calibrate(2), BreathError.Ok, "calibrate");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Calibrated) > 0; };
    });
    bt_then(function()
    {
        var _i = breath_get_info(), _c = bt_last(BreathEventType.Calibrated);
        bt_log($"  room: noise {round(_i.noise)} dB, level {round(_i.level)} dB, calibrated {_c.value} {_c.name}, load {string_format(_i.load, 1, 3)}");
        bt_ok(_c.value == 1, "the room was learnt");
        bt_person_ask("BLOW on the microphone for 2 seconds", function() { return bt_count(BreathEventType.BlowEnd) > 0; });
    });
    bt_then(function()
    {
        var _b = bt_last(BreathEventType.BlowStart), _e = bt_last(BreathEventType.BlowEnd);
        bt_log($"  blow: after {bt_person_time(BreathEventType.BlowStart)} s, strongest {string_format(_e.value, 1, 2)}, {string_format(_e.duration, 1, 2)} s long; {bt_heard()}");
        bt_ok(bt_count(BreathEventType.BlowStart) >= 1, "a blow was heard");
        bt_person_ask("CLAP twice", function() { return bt_count(BreathEventType.ClapsEnd) > 0 && bt_last(BreathEventType.ClapsEnd).count >= 2; });
    });
    bt_then(function()
    {
        var _e = bt_last(BreathEventType.ClapsEnd);
        bt_log($"  claps: after {bt_person_time(BreathEventType.Clap)} s, rows {bt_count(BreathEventType.ClapsEnd)}, the last of {_e.count} at {round(_e.value)} a minute; {bt_heard()}");
        bt_ok(_e.count >= 2, "two claps in a row were heard");
        // numbers only: when each clap came (s after the one before), how strong, and which of its row
        var _l = "", _p = -1, _v = global.bt_state.events;
        for (var _i = 0; _i < array_length(_v) && _i < 400; _i++)
            if (_v[_i].type == BreathEventType.Clap)
            {
                var _w = _v[_i].heard_at - _v[_i].age * 1000;
                _l += $" {_p < 0 ? "-" : string_format((_w - _p) / 1000, 1, 2)}s/{string_format(_v[_i].value, 1, 2)}/#{_v[_i].count}";
                _p = _w;
            }
        bt_log($"  each clap (gap/strength/#):{_l}");
        bt_person_ask("Say \"aaaa\" for 2 seconds", function() { return bt_person_vowels()[0] > 0 && bt_count(BreathEventType.VoiceEnd) > 0; });
    });
    bt_then(function()
    {
        var _v = bt_person_vowels();
        bt_log($"  voice: after {bt_person_time(BreathEventType.VoiceStart)} s, pitch {round(bt_last(BreathEventType.VoiceStart).value)} Hz, vowels a {_v[0]}, e {_v[1]}, i {_v[2]}, o {_v[3]}, u {_v[4]}; {bt_heard()}");
        bt_ok(_v[0] > 0, "an a was heard");
        global.bt_state.say = "Thank you! Now quiet for 5 seconds";
        bt_forget();
        global.bt_state.shared.since = current_time;
        global.bt_state.wait = function() { return current_time - global.bt_state.shared.since > 5000; };
    });
    bt_then(function()
    {
        bt_log($"  5 quiet seconds: {bt_heard()}");
        global.bt_state.say = "";
        breath_stop();
    });
}
/// Allow, a quiet second, then four times "CLAP twice" (12 s each). Only numbers are logged
function bt_person_claps()
{
    var _s = global.bt_state.shared;
    global.bt_state.limit = 60 * 200;
    _s.answer = undefined;
    _s.since = current_time;
    _s.round = 0;
    _s.pairs = 0;
    global.bt_state.say = "The phone asks for the microphone: please answer it";
    breath_request_permission(function(_granted) { global.bt_state.shared.answer = _granted; });
    global.bt_state.wait = function() { return global.bt_state.shared.answer != undefined || current_time - global.bt_state.shared.since > 180000; };
    bt_then(function()
    {
        var _s = global.bt_state.shared;
        bt_log($"  answer: {_s.answer == undefined ? "none in 3 minutes" : string(_s.answer)} after {round((current_time - _s.since) / 1000)} s");
        if (_s.answer != true) { bt_ok(false, "the person allowed the microphone"); global.bt_state.say = ""; global.bt_state.steps = []; return; }
        bt_code(breath_start(undefined, bt_listen), BreathError.Ok, "start");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Started) + bt_count(BreathEventType.Failed) > 0; };
    });
    bt_then(function()
    {
        global.bt_state.say = "Please be quiet for a moment";
        bt_code(breath_calibrate(1), BreathError.Ok, "calibrate");
        global.bt_state.wait = function() { return bt_count(BreathEventType.Calibrated) + bt_count(BreathEventType.Failed) > 0; };
    });
    for (var _r = 0; _r < 4; _r++)
        bt_then(function()
        {
            var _s = global.bt_state.shared;
            bt_person_claps_log();
            _s.round++;
            bt_person_ask($"CLAP twice, quickly ({_s.round} of 4)", function() { return current_time - global.bt_state.shared.since > 12000; });
        });
    bt_then(function()
    {
        bt_person_claps_log();
        bt_log($"  rows of 2 or more: {global.bt_state.shared.pairs} of 4");
        bt_ok(global.bt_state.shared.pairs > 0, "two claps in a row were heard");
        global.bt_state.say = "";
        breath_stop();
    });
}
/// The numbers since the last prompt: each clap and row
function bt_person_claps_log()
{
    var _s = global.bt_state.shared, _v = global.bt_state.events;
    for (var _i = 0; _i < array_length(_v) && _i < 300; _i++)
    {
        var _e = _v[_i];
        if (_e.type == BreathEventType.Clap) bt_log($"  {string_format((_e.heard_at - _s.since) / 1000, 1, 2)} CLAP #{_e.count} strength {string_format(_e.value, 1, 2)}");
        else if (_e.type == BreathEventType.ClapsEnd) { bt_log($"  ROW of {_e.count}"); if (_e.count >= 2) _s.pairs++; }
        else if (_e.type == BreathEventType.Calibrated) bt_log($"  room: noise {round(breath_get_info().noise)} dB");
    }
}

function bt_person_ask(_text, _done)
{
    var _s = global.bt_state.shared;
    global.bt_state.say = _text;
    bt_forget();
    _s.since = current_time;
    _s.done = _done;
    global.bt_state.wait = function() { var _s = global.bt_state.shared; return _s.done() || current_time - _s.since > 45000; };
}
/// Seconds from the words on the screen to the first such event, -1 = none
function bt_person_time(_type)
{
    var _e = global.bt_state.events;
    for (var _i = 0; _i < array_length(_e); _i++) if (_e[_i].type == _type) return string_format((_e[_i].heard_at - global.bt_state.shared.since) / 1000, 1, 1);
    return -1;
}
function bt_person_vowels()
{
    var _n = [0, 0, 0, 0, 0], _e = global.bt_state.events;
    for (var _i = 0; _i < array_length(_e); _i++) if (_e[_i].type == BreathEventType.Vowel && _e[_i].vowel >= 0) _n[_e[_i].vowel]++;
    return _n;
}

function bt_shutdown()
{
    bt_open();
    bt_sound(BreathSound.Blow, 1);
    breath_shutdown();
    bt_ok(!breath_is_running(), "shut down");
    breath_shutdown();
    bt_then(function() { bt_forget(); bt_open(); bt_sound(BreathSound.Clap); bt_hear(); });
    bt_then(function() { bt_same(bt_count(BreathEventType.Clap), 1, "it starts again after a shutdown"); breath_stop(); });
}
