"""Makes a copy of the demo that also holds GMMicrophone, to prove that both work in one game:
    python tools/with_gmmicrophone.py <GMMicrophone's project folder> <new folder>
The autotest then has one more part: both use the microphone at the same time, then breath_feed gets mic_pcm_next's sound."""
import pathlib, re, shutil, sys
src, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
root = pathlib.Path(__file__).resolve().parents[1] / 'source/GMBreath_gml'
shutil.rmtree(out, ignore_errors=True)
shutil.copytree(root, out, ignore=shutil.ignore_patterns('out', 'output', 'third_party'))
shutil.copytree(src / 'extensions/GMMicrophone', out / 'extensions/GMMicrophone', ignore=shutil.ignore_patterns('source'))
shutil.copytree(src / 'scripts/GMMicrophone_API', out / 'scripts/GMMicrophone_API')
for f in (out / 'extensions/GMMicrophone/GMMicrophone.yy', out / 'scripts/GMMicrophone_API/GMMicrophone_API.yy'): # its folder is not in this project
    f.write_text(re.sub(r'"path":\s*"folders/[^"]*"', '"path":"GMBreath.yyp"', re.sub(r'("parent":\s*\{\s*"name":\s*)"[^"]*"', r'\1"GMBreath"', f.read_text(encoding='utf-8'))), encoding='utf-8', newline='\n')
s = out / 'scripts/scr_br_neighbour'
s.mkdir()
(s / 'scr_br_neighbour.yy').write_text((out / 'scripts/scr_br_tests/scr_br_tests.yy').read_text().replace('scr_br_tests', 'scr_br_neighbour'), newline='\n')
(s / 'scr_br_neighbour.gml').write_text('''
function bt_neighbour()
{
    mic_set_option(MIC_OPTION.TRANSMIT, 1);
    mic_set_option(MIC_OPTION.PCM_TAP, 1);
    mic_set_option(MIC_OPTION.NOISE_SUPPRESSION, 0);
    bt_same(mic_start(-1), 0, "mic_start");
    global.bt_state.shared.pcm = buffer_create(1920, buffer_fixed, 1);
    global.bt_state.shared.bytes = 0;
    var _o = new BreathOptions();
    breath_start(_o, bt_listen);
    global.bt_state.shared.until = current_time + 13000;
    global.bt_state.wait = function()
    {
        var _n;
        for (var _i = 0; _i < 50; _i++) { _n = mic_pcm_next(global.bt_state.shared.pcm, 0); if (_n <= 0) break; global.bt_state.shared.bytes += _n; }
        return current_time > global.bt_state.shared.until;
    };
    bt_then(function()
    {
        bt_log($"  both at once: GMMicrophone {global.bt_state.shared.bytes / 96000} s, GMBreath {breath_get_info().time} s, {bt_heard()}");
        bt_near(global.bt_state.shared.bytes / 96000, 13, 2, "GMMicrophone's sound");
        bt_near(breath_get_info().time, 13, 2, "GMBreath's sound");
        bt_ok(bt_count(BreathEventType.BlowStart) >= 1 && bt_count(BreathEventType.Clap) >= 2, "and it hears");
        breath_start(bt_feed_options(), bt_listen);
    });
    bt_then(function()
    {
        bt_forget();
        global.bt_state.shared.until = current_time + 13000;
        global.bt_state.wait = function()
        {
            var _n;
            for (var _i = 0; _i < 50; _i++) { _n = mic_pcm_next(global.bt_state.shared.pcm, 0); if (_n <= 0) break; breath_feed(global.bt_state.shared.pcm, 0, _n div 2, 48000, BreathFormat.Int16); }
            return current_time > global.bt_state.shared.until;
        };
    });
    bt_then(function()
    {
        bt_log($"  fed with mic_pcm_next: {breath_get_info().time} s, {bt_heard()}");
        bt_near(breath_get_info().time, 13, 2, "fed sound");
        bt_ok(bt_count(BreathEventType.VoiceStart) >= 1, "a voice through GMMicrophone");
        mic_stop();
        buffer_delete(global.bt_state.shared.pcm);
    });
}
''', encoding='utf-8', newline='\n')
p = out / 'GMBreath.yyp'
t = p.read_text(encoding='utf-8')
add = ''.join('    {"id":{"name":"%s","path":"%s",},},\n' % r for r in [('GMMicrophone', 'extensions/GMMicrophone/GMMicrophone.yy'), ('GMMicrophone_API', 'scripts/GMMicrophone_API/GMMicrophone_API.yy'), ('scr_br_neighbour', 'scripts/scr_br_neighbour/scr_br_neighbour.yy')])
p.write_text(t.replace('"resources":[\n', '"resources":[\n' + add, 1), encoding='utf-8', newline='\n')
print('made', out)
