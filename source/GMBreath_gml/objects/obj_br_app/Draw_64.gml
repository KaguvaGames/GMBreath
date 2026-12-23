draw_clear(DEMO_BACK);
if (scene != undefined)
{
    scene.draw();
    demo_text(DEMO_W / 2, 572, scene.help, #ffffff, 1, fa_center);
    // under the game: what is listened to, and what is heard
    demo_box(0, DEMO_FLOOR, DEMO_W, DEMO_H - DEMO_FLOOR, DEMO_BACK);
    if (demo_click(20, 612, 200, 40, microphone ? "Microphone on" : "Microphone", microphone) && !autotest) { microphone = !microphone; listen(); }
    if (demo_click(20, 660, 200, 40, "Learn the room") && breath_calibrate(2) != BreathError.Ok) note = breath_last_error();
    demo_meter(240, 612, 160, "heard", breath_axis(BreathAxis.Level), DEMO_GOOD);
    demo_meter(240, 636, 160, "blow", breath_axis(BreathAxis.Blow), #7fc8ff);
    demo_meter(240, 660, 160, "voice", breath_axis(BreathAxis.Loudness), DEMO_HOT);
    var _i = breath_get_info();
    demo_text(240, 684, _i.calibrating ? "be quiet, it learns..." : (_i.clipping ? "too loud for the microphone" : $"room {round(_i.noise)} dB"), DEMO_SOFT);
    if (microphone) demo_text(500, 620, note == "" ? "Nothing is recorded or sent." : note, note == "" ? DEMO_SOFT : DEMO_HOT);
    else
    {
        demo_text(500, 608, note == "" ? "Without a microphone: press the keys, or touch here" : note, note == "" ? DEMO_SOFT : DEMO_HOT);
        for (var _k = 0; _k < array_length(scene.keys); _k++)
            if (demo_click(500 + _k * (page == 2 ? 76 : 160), 634, page == 2 ? 66 : 150, 44, scene.keys[_k][0]) && !autotest) demo_sound(scene.keys[_k][1], scene.keys[_k][2], 0.8, page == 2 ? _k : undefined);
    }
    for (var _n = 0; _n < array_length(news); _n++) demo_text(1000, 610 + _n * 20, news[_n], merge_color(DEMO_TEXT, DEMO_BACK, _n * 0.17));
}
demo_box(0, 0, DEMO_W, DEMO_TOP - 1, DEMO_BACK);
for (var _i = 0; _i < 5; _i++)
{
    var _w = DEMO_W / 5, _x = _i * _w;
    demo_box(_x + 2, 4, _w - 5, 50, _i == page ? #2f6f8f : #26313d);
    demo_text(_x + 14, 20, names[_i], c_white);
}
if (page == 4)
{
    var _t = global.bt_state, _n = array_length(_t.lines);
    demo_text(24, 66, $"{_t.passed} passed, {_t.failed} failed{_t.done ? "" : ", testing " + _t.part}", _t.failed == 0 ? DEMO_GOOD : #e07a5f, 1.4);
    for (var _i = max(0, _n - 28); _i < _n; _i++) demo_text(24, 96 + (_i - max(0, _n - 28)) * 22, _t.lines[_i]);
    if (_t.say != "") // a person is asked to do something: big enough for a phone at arm's length
    {
        demo_box(80, 250, DEMO_W - 160, 200, #2f6f8f);
        demo_text(DEMO_W / 2, 305, _t.say, c_white, 2.2, fa_center);
        demo_meter(DEMO_W / 2 - 150, 400, 260, "heard", breath_axis(BreathAxis.Level), DEMO_GOOD);
    }
}
