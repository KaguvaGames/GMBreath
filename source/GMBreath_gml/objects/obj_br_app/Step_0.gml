/// @desc The page, the keys, the autotest
if (page == 4) bt_step();
else if (turn < 0 && autotest) { frames++; if (frames > 30) { turn = 0; frames = 0; open_page(order[0]); } exit; } // let the window appear
else if (scene != undefined)
{
    if (autotest) scene.play(frames);
    scene.step(min(delta_time / 1000000, 0.05));
    if (!microphone && !autotest) for (var _i = 0; _i < array_length(scene.keys); _i++) if (keyboard_check_pressed(string_ord_at(scene.letters, _i + 1))) demo_sound(scene.keys[_i][1], scene.keys[_i][2], 0.8, page == 2 ? _i : undefined);
}

if (!autotest)
{
    for (var _i = 0; _i < 5; _i++) if (keyboard_check_pressed(vk_f1 + _i)) open_page(_i);
    if (mouse_check_button_pressed(mb_left) && device_mouse_y_to_gui(0) < DEMO_TOP) open_page(clamp(device_mouse_x_to_gui(0) div (DEMO_W / 5), 0, 4));
    exit;
}

// the autotest: each page for a while, and a picture of it
frames++;
if (page == 4 && !global.bt_state.done) { frames = 0; exit; }
var _wait = page == 4 ? 5 : [155, 200, 160, 240][page];
if (frames == _wait) shot = ["blow", "clap", "sing", "hand", "tests"][page];
if (frames < _wait + 3 + (os_browser == browser_not_a_browser ? 0 : 90)) exit; // in a browser the picture is taken from outside, a little later
frames = 0;
turn++;
if (turn < array_length(order)) { open_page(order[turn]); exit; }
var _t = global.bt_state, _text = $"GMBreath {breath_get_version()}, on os {os_type}, browser {os_browser}\n", _result = _t.failed == 0 && _t.passed > 400 ? "PASS" : "FAIL";
for (var _i = 0; _i < array_length(_t.lines); _i++) _text += _t.lines[_i] + "\n";
_text += $"{_t.passed} passed, {_t.failed} failed\nRESULT={_result}\n";
show_debug_message($"GBR: {_t.passed} passed, {_t.failed} failed RESULT={_result}");
turn = 0;
autotest = false;
if (os_browser == browser_not_a_browser)
{
    var _f = file_text_open_write("gmbreath_autotest_log.txt");
    file_text_write_string(_f, _text);
    file_text_close(_f);
    if (os_type != os_ios) game_end(); // an iPhone app does not end itself: the log is on the screen and in the file
}
