/// The demo's controller: one tiny game at a time, the microphone's buttons and meters, and the autotest
names = ["F1 Blow", "F2 Clap", "F3 Sing", "F4 Hand", "F5 Tests"];
page = -1;
scene = undefined;
news = [];           // what happened, for the lower right corner
microphone = false;  // the demo starts in the made-up room: the microphone opens when the player presses its button
note = "";
draw_set_font(-1);
display_set_gui_size(DEMO_W, DEMO_H);
if (os_browser == browser_not_a_browser && os_type != os_android && os_type != os_ios) window_set_size(DEMO_W, DEMO_H);

// Unattended run: GMBREATH_AUTOTEST=1, the argument -autotest, or ?autotest=1 in a browser. Tests, then pictures of every
// page, then the log file, and the game ends
autotest = DEMO_AUTOTEST || (os_browser == browser_not_a_browser && environment_get_variable("GMBREATH_AUTOTEST") != "");
for (var _i = 0; _i <= parameter_count(); _i++) if (string_pos("autotest", parameter_string(_i)) > 0) autotest = true;
order = [4, 0, 1, 2, 3];
turn = -1;
frames = 0;
shot = "";

heard = function(_event)
{
    var _what = "";
    switch (_event.type)
    {
        case BreathEventType.Started: _what = $"listening: {_event.name}"; note = ""; break;
        case BreathEventType.Failed: _what = "no microphone"; note = _event.name; microphone = false; break;
        case BreathEventType.Calibrated: _what = _event.value == 1 ? "learnt" : _event.name; break;
        case BreathEventType.BlowStart: _what = "blow"; break;
        case BreathEventType.BlowEnd: _what = $"blow ends, {string_format(_event.duration, 1, 1)} s"; break;
        case BreathEventType.Clap: _what = $"clap {_event.count}"; break;
        case BreathEventType.ClapPattern: _what = $"pattern {_event.name}"; break;
        case BreathEventType.Vowel: _what = $"vowel {breath_vowel_name(_event.vowel)}"; break;
        case BreathEventType.SonarReady: _what = "the tones are heard"; break;
        case BreathEventType.SonarUnavailable: _what = "no sonar here"; break;
        case BreathEventType.HandNear: _what = "hand nearer"; break;
        case BreathEventType.HandAway: _what = "hand away"; break;
    }
    if (_what != "") array_insert(news, 0, _what);
    if (array_length(news) > 5) array_pop(news);
    if (scene != undefined) scene.event(_event);
};
listen = function()
{
    var _o = new BreathOptions();
    _o.source = microphone ? BreathSource.Microphone : BreathSource.Simulation;
    breath_start(_o, heard);
};
open_page = function(_page)
{
    if (scene != undefined && variable_struct_exists(scene, "clean")) scene.clean();
    var _tested = page == 4;
    scene = undefined;
    page = _page;
    if (_page == 4)
    {
        if (!variable_global_exists("bt_state") || global.bt_state.done) bt_start();
        return;
    }
    if (_tested) { bt_fresh(); listen(); }
    switch (_page)
    {
        case 0: scene = new DemoBalloon(); break;
        case 1: scene = new DemoFrog(); break;
        case 2: scene = new DemoFish(); break;
        case 3: scene = new DemoBat(); break;
    }
};

if (autotest) exception_unhandled_handler(function(_e)
{
    show_debug_message($"GBR: exception {_e.longMessage}");
    if (os_browser == browser_not_a_browser)
    {
        var _f = file_text_open_write("gmbreath_autotest_log.txt");
        if (variable_global_exists("bt_state")) for (var _i = 0; _i < array_length(global.bt_state.lines); _i++) file_text_write_string(_f, global.bt_state.lines[_i] + "\n");
        file_text_write_string(_f, $"{_e.longMessage}\nRESULT=FAIL\n");
        file_text_close(_f);
    }
    return 1;
});
else
{
    listen();
    open_page(0);
}
