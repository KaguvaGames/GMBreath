// The demo: a tiny game for each input. obj_br_app shows one at a time.
//   blow a balloon over the hills, clap a frog over the logs, sing a fish through the sea, move a bat with your hand
// Each has step(), draw(), event(_event) and play(_frame): what a player would do, for the autotest's pictures.

#macro DEMO_W 1280
#macro DEMO_H 720
#macro DEMO_AUTOTEST false // the Android and iOS scripts turn it on: there are no environment variables
#macro Autotest:DEMO_AUTOTEST true // the configuration Autotest does too
#macro DEMO_HAND false // br_apk.ps1 -Hand: a person allows the microphone, blows, claps and sings, after the other parts (GMBREATH_HAND=1 elsewhere)
#macro DEMO_OPEN false // br_apk.ps1 -Open: the autotest also opens the microphone, for the emulator
#macro DEMO_BACK #141a22
#macro DEMO_LINE #3a4a5c
#macro DEMO_TEXT #dce6f0
#macro DEMO_SOFT #8fa3b8
#macro DEMO_HOT #ffb347
#macro DEMO_GOOD #81c995
#macro DEMO_TOP 60 // over it: the pages as buttons for a finger, on every page
#macro DEMO_FLOOR 600 // under it: the microphone's buttons and meters

function demo_text(_x, _y, _text, _color = DEMO_TEXT, _scale = 1, _align = fa_left)
{
    draw_set_halign(_align);
    draw_text_transformed_color(_x, _y, _text, _scale, _scale, 0, _color, _color, _color, _color, 1);
    draw_set_halign(fa_left);
}
function demo_box(_x, _y, _w, _h, _color)
{
    draw_rectangle_color(_x, _y, _x + _w, _y + _h, _color, _color, _color, _color, false);
}
function demo_dot(_x, _y, _r, _color) { draw_circle_color(_x, _y, _r, _color, _color, false); }
function demo_oval(_x, _y, _rx, _ry, _color) { draw_ellipse_color(_x - _rx, _y - _ry, _x + _rx, _y + _ry, _color, _color, false); }
/// A bar from 0 to 1 with its name
function demo_meter(_x, _y, _w, _name, _value, _color)
{
    demo_text(_x, _y, _name, DEMO_SOFT);
    demo_box(_x + 70, _y + 4, _w, 10, #2b3746);
    if (_value > 0) demo_box(_x + 70, _y + 4, _w * clamp(_value, 0, 1), 10, _color);
}
/// A button on the screen: true when it was clicked or touched just now
function demo_click(_x, _y, _w, _h, _text, _lit = false)
{
    var _over = point_in_rectangle(device_mouse_x_to_gui(0), device_mouse_y_to_gui(0), _x, _y, _x + _w, _y + _h);
    demo_box(_x, _y, _w, _h, _lit ? #2f7f5f : (_over ? #3f5f80 : #2b3b4d));
    demo_text(_x + _w / 2, _y + _h / 2 - 8, _text, DEMO_TEXT, 1, fa_center);
    return _over && mouse_check_button_pressed(mb_left);
}
/// Puts a made-up sound into the made-up room: without a microphone the demo is played like that
function demo_sound(_sound, _seconds = undefined, _strength = 0.8, _vowel = undefined, _pitch = undefined)
{
    var _s = new BreathSimulated();
    _s.sound = _sound;
    _s.seconds = _seconds;
    _s.strength = _strength;
    _s.vowel = _vowel;
    _s.pitch = _pitch;
    breath_simulate(_s);
}

// ------------------------------------------------------------------------------------------------ blow: the balloon

function DemoBalloon() constructor
{
    help = "Blow: the balloon climbs, the harder the faster. Catch the stars.";
    keys = [["B  blow", BreathSound.Blow, 1], ["P  puff", BreathSound.Blow, 0.3]];
    letters = "BP";
    y = 420; speed_y = 0; far = 0; points = 0; blow = 0;
    stars = [];
    for (var _i = 0; _i < 6; _i++) array_push(stars, [700 + _i * 220, 160 + (_i * 137) mod 320]);

    static event = function(_event) {};
    static step = function(_dt)
    {
        blow = breath_axis(BreathAxis.Blow);
        speed_y += (170 - blow * 620 - speed_y * 1.6) * _dt;
        y += speed_y * _dt;
        if (y > 500) { y = 500; speed_y = min(0, speed_y); }
        if (y < 110) { y = 110; speed_y = max(0, speed_y); }
        far += 150 * _dt;
        for (var _i = 0; _i < 6; _i++)
        {
            var _s = stars[_i];
            _s[0] -= 150 * _dt;
            if (point_distance(_s[0], _s[1], 330, y) < 62) { points++; _s[0] = -100; }
            if (_s[0] < -40) { _s[0] += 1360; _s[1] = irandom_range(130, 480); }
        }
    };
    static draw = function()
    {
        draw_rectangle_color(0, DEMO_TOP, DEMO_W, DEMO_FLOOR, #16324f, #16324f, #4a7a9c, #4a7a9c, false);
        for (var _i = 0; _i < 9; _i++) demo_oval(1500 - (far * 0.5 + _i * 200) mod 1800, 640, 190, 130 + (_i * 37) mod 60, #27543f);
        demo_box(0, 570, DEMO_W, 30, #1f4432);
        for (var _i = 0; _i < 6; _i++) { demo_dot(stars[_i][0], stars[_i][1], 15, DEMO_HOT); demo_dot(stars[_i][0], stars[_i][1], 8, #fff2c0); }
        // the flame under the balloon shows the strength
        if (blow > 0) demo_oval(330, y + 52 + blow * 8, 8 + blow * 5, 6 + blow * 22, #ff9040);
        demo_oval(330, y, 50, 56, #e4572e);
        demo_oval(330, y, 26, 56, #f4a08a);
        draw_line_width_color(306, y + 48, 318, y + 78, 2, #c9b08a, #c9b08a);
        draw_line_width_color(354, y + 48, 342, y + 78, 2, #c9b08a, #c9b08a);
        demo_box(316, y + 76, 28, 20, #9a6a3a);
        demo_text(1250, 68, string(points), c_white, 2.4, fa_right);
        demo_text(24, 92, $"strength {string_format(blow, 1, 2)}", DEMO_TEXT, 1.2);
        if (breath_get_blow().wind > 0.4) demo_text(24, 118, "There is wind on the microphone", DEMO_HOT);
    };
    static play = function(_frame) { if (_frame mod 70 == 60) demo_sound(BreathSound.Blow, 0.8, 0.7); };
}

// ------------------------------------------------------------------------------------------------ claps: the frog

function DemoFrog() constructor
{
    help = "Clap: the frog jumps. Clap again in the air for a second jump. x.x.xxx makes fireworks.";
    keys = [["C  clap", BreathSound.Clap, undefined], ["V  double clap", BreathSound.Clap, 0.5]];
    letters = "CV";
    y = 0; speed_y = 0; jumps = 0; points = 0; said = ""; sparks = [];
    logs = [900, 1300, 1800, 2200];
    breath_clap_pattern_add("fireworks", "x.x.xxx");

    static event = function(_event)
    {
        switch (_event.type)
        {
            case BreathEventType.Clap: if (jumps < 2) { jumps++; speed_y = -620 - 160 * _event.value; } break;
            case BreathEventType.ClapsEnd: said = $"{_event.count} clap{_event.count == 1 ? "" : "s"}" + (_event.value > 0 ? $", {round(_event.value)} a minute" : ""); break;
            case BreathEventType.ClapPattern:
                if (_event.name == "fireworks") repeat (90) array_push(sparks, [640, 260, random_range(-420, 420), random_range(-420, 300), make_color_hsv(irandom(255), 170, 255), 1.4]);
                break;
        }
    };
    static step = function(_dt)
    {
        speed_y += 1700 * _dt;
        y += speed_y * _dt;
        if (y > 0) { y = 0; speed_y = 0; jumps = 0; }
        for (var _i = 0; _i < 4; _i++)
        {
            logs[_i] -= 260 * _dt;
            if (logs[_i] < -60) { logs[_i] += 1760 + irandom(160); points++; }
            if (abs(logs[_i] - 260) < 44 && y > -46) { y = min(y, -46); speed_y = min(speed_y, 0); jumps = 0; } // it sits on the log: nobody loses here
        }
        for (var _i = array_length(sparks) - 1; _i >= 0; _i--)
        {
            var _s = sparks[_i];
            _s[0] += _s[2] * _dt; _s[1] += _s[3] * _dt; _s[3] += 300 * _dt; _s[5] -= _dt;
            if (_s[5] <= 0) array_delete(sparks, _i, 1);
        }
    };
    static draw = function()
    {
        draw_rectangle_color(0, DEMO_TOP, DEMO_W, DEMO_FLOOR, #2a2350, #2a2350, #7a4a6c, #7a4a6c, false);
        demo_dot(1080, 160, 44, #f7e7b0);
        demo_box(0, 520, DEMO_W, 80, #2d5a35);
        for (var _i = 0; _i < 4; _i++) { demo_box(logs[_i] - 38, 476, 76, 44, #7a5230); demo_oval(logs[_i] + 38, 498, 9, 22, #b98a55); demo_oval(logs[_i] - 38, 498, 9, 22, #7a5230); }
        var _fy = 500 + y;
        demo_oval(260, _fy, 36, 22, #5cbf4a);
        demo_oval(232, _fy + 14, 16, 8 + (y < 0 ? 8 : 0), #4aa33b);
        demo_oval(286, _fy + 16, 12, 6, #4aa33b);
        demo_dot(278, _fy - 20, 11, #5cbf4a); demo_dot(280, _fy - 22, 7, c_white); demo_dot(282, _fy - 22, 3, c_black);
        for (var _i = 0; _i < array_length(sparks); _i++) demo_dot(sparks[_i][0], sparks[_i][1], 5, sparks[_i][4]);
        demo_text(1250, 68, string(points), c_white, 2.4, fa_right);
        demo_text(24, 92, said, DEMO_TEXT, 1.2);
    };
    static play = function(_frame) { if (_frame == 60) { var _wait = [0.33, 0.33, 0.13, 0.13, 0]; for (var _i = 0; _i < 5; _i++) { demo_sound(BreathSound.Clap); if (_wait[_i] > 0) demo_sound(BreathSound.Quiet, _wait[_i]); } } };
    static clean = function() { breath_clap_pattern_clear(); };
}

// ------------------------------------------------------------------------------------------------ vowels: the fish

function DemoFish() constructor
{
    help = "Sing a vowel and change it without a pause: the fish swims to its place. High and low steer too.";
    keys = [["A", BreathSound.Sing, 0.9], ["E", BreathSound.Sing, 0.9], ["I", BreathSound.Sing, 0.9], ["O", BreathSound.Sing, 0.9], ["U", BreathSound.Sing, 0.9]];
    letters = "AEIOU";
    places = [[0, 0.95], [0.6, 0.15], [0.95, -0.85], [-0.7, 0.1], [-0.95, -0.85]];
    x = 640; y = 320; points = 0; teaching = -1; note = ""; voice = breath_get_voice(); look = 1;
    food = [900, 200];

    static put = function(_px, _py) { return [640 + _px * 430, 324 + _py * 190]; };
    static event = function(_event)
    {
        if (_event.type != BreathEventType.Calibrated || teaching < 0) return;
        note = _event.value == 1 ? "" : _event.name;
        teaching = _event.value == 1 && teaching < 4 ? teaching + 1 : -1;
        if (teaching >= 0) breath_calibrate_vowel(teaching, 0.8);
        else if (_event.value == 1) note = "Learnt. The places are yours now.";
    };
    static step = function(_dt)
    {
        voice = breath_get_voice();
        if (voice.active)
        {
            var _to = put(voice.x, clamp(voice.y - voice.pitch_axis * 0.25, -1.1, 1.1));
            if (abs(_to[0] - x) > 8) look = sign(_to[0] - x);
            x = lerp(x, _to[0], 1 - exp(-_dt * 5));
            y = lerp(y, _to[1], 1 - exp(-_dt * 5));
        }
        if (point_distance(x, y, food[0], food[1]) < 60) { points++; var _p = places[irandom(4)]; food = put(_p[0] * random_range(0.8, 1), _p[1] * random_range(0.8, 1)); }
    };
    static draw = function()
    {
        draw_rectangle_color(0, DEMO_TOP, DEMO_W, DEMO_FLOOR, #1f6f8f, #1f6f8f, #0d2f4a, #0d2f4a, false);
        for (var _i = 0; _i < 5; _i++)
        {
            var _p = put(places[_i][0], places[_i][1]), _share = [voice.a, voice.e, voice.i, voice.o, voice.u][_i];
            demo_dot(_p[0], _p[1], 34 + 26 * _share, merge_color(#2a7f9c, DEMO_HOT, _share));
            demo_text(_p[0], _p[1] - 18, breath_vowel_name(_i), c_white, 2.2, fa_center);
        }
        demo_dot(food[0], food[1], 9, #ffd0e0);
        demo_oval(x, y, 38, 22, #ff8a3d);
        draw_triangle_color(x - look * 32, y, x - look * 62, y - 20, x - look * 62, y + 20, #ff8a3d, #ffb070, #ffb070, false);
        demo_dot(x + look * 20, y - 5, 5, c_white); demo_dot(x + look * 21, y - 5, 2, c_black);
        // an open mouth when somebody sings
        if (voice.active) demo_oval(x + look * 36, y + 4, 4 + 5 * voice.loudness, 4 + 8 * voice.loudness, #7a2a10);
        demo_text(1250, 68, string(points), c_white, 2.4, fa_right);
        if (voice.active) demo_text(24, 92, $"{round(voice.pitch)} Hz, {breath_vowel_name(voice.vowel)} {round(voice.sure * 100)}%", DEMO_TEXT, 1.2);
        if (teaching >= 0) demo_text(640, 68, $"Sing \"{breath_vowel_name(teaching)}\" and hold it", DEMO_HOT, 2, fa_center);
        else demo_text(640, 74, note, DEMO_GOOD, 1.2, fa_center);
        if (demo_click(24, 540, 230, 40, teaching >= 0 ? "Stop" : "Show my own vowels", teaching >= 0))
        {
            if (teaching >= 0) { teaching = -1; breath_calibrate_cancel(); }
            else if (breath_calibrate_vowel(0, 0.8) == BreathError.Ok) { teaching = 0; note = ""; }
            else note = breath_last_error();
        }
    };
    static play = function(_frame) { if (_frame mod 70 == 5) demo_sound(BreathSound.Sing, 1.1, 0.7, [2, 0, 4][(_frame div 70) mod 3], 130); };
    static clean = function() { breath_calibrate_cancel(); };
}

// ------------------------------------------------------------------------------------------------ sonar: the bat

function DemoBat() constructor
{
    help = "Hold the flat hand 10 to 30 cm in front of the device: nearer moves the bat right, away moves it left.";
    keys = [["N  nearer", BreathSound.HandNear, 0.6], ["M  away", BreathSound.HandAway, 0.6]];
    letters = "NM";
    x = 640; ball = [640, 200, 260, 240]; points = 0; hand = breath_get_hand();

    static event = function(_event) {};
    static step = function(_dt)
    {
        hand = breath_get_hand();
        x = lerp(x, 640 + breath_axis(BreathAxis.Hand) * 520, 1 - exp(-_dt * 12));
        ball[0] += ball[2] * _dt; ball[1] += ball[3] * _dt;
        if (ball[0] < 20 || ball[0] > 1260) { ball[2] = -ball[2]; ball[0] = clamp(ball[0], 20, 1260); }
        if (ball[1] < DEMO_TOP + 20) { ball[3] = abs(ball[3]); ball[1] = DEMO_TOP + 20; }
        if (ball[3] > 0 && ball[1] > 530 && ball[1] < 566 && abs(ball[0] - x) < 130) { ball[3] = -abs(ball[3]); ball[2] += (ball[0] - x) * 1.5; points++; }
        if (ball[1] > 640) { ball = [640, 200, choose(-1, 1) * 260, 240]; points = 0; }
    };
    static draw = function()
    {
        draw_rectangle_color(0, DEMO_TOP, DEMO_W, DEMO_FLOOR, #1b1b2c, #1b1b2c, #2c2450, #2c2450, false);
        var _on = breath_is_enabled(BreathDetector.Sonar);
        demo_box(x - 120, 548, 240, 18, _on && hand.ready ? #72e0b5 : DEMO_LINE);
        demo_dot(ball[0], ball[1], 15, #ffd166);
        demo_text(1250, 68, string(points), c_white, 2.4, fa_right);
        if (demo_click(24, 92, 230, 40, _on ? "Tones off" : "Tones on", _on)) breath_enable(BreathDetector.Sonar, !_on);
        var _text = "The tones are off. They are very high and quiet; children, dogs and cats can hear them.";
        if (_on) _text = hand.unavailable ? "This device can't: its microphone does not hear its speaker's high tones" : (hand.ready ? $"Ready, signal {round(hand.signal)} dB, hand {round(hand.speed)} cm/s" : "Listening for the tones...");
        demo_text(24, 144, _text, _on && hand.unavailable ? DEMO_HOT : DEMO_TEXT);
    };
    static play = function(_frame)
    {
        if (_frame == 5) breath_enable(BreathDetector.Sonar, true);
        if (_frame > 100 && _frame mod 80 == 30) demo_sound((_frame div 80) mod 2 ? BreathSound.HandNear : BreathSound.HandAway, 0.7);
    };
    static clean = function() { breath_enable(BreathDetector.Sonar, false); }; // no tones on the other pages
}
