"""Writes the demo's .yy files and GMBreath.yyp by hand (never gm-cli resourcetool): python tools/gen_demo_yy.py"""
import os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
G = os.path.join(ROOT, 'source', 'GMBreath_gml')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from demo_templates import *

# event file -> (number, type)
EV = {"Create_0": (0, 0), "Step_0": (0, 3), "Draw_0": (0, 8), "Draw_64": (64, 8), "Draw_75": (75, 8), "CleanUp_0": (0, 12)}
d = os.path.join(G, 'objects', 'obj_br_app')
write(os.path.join(d, 'obj_br_app.yy'), object_yy('obj_br_app', [EV[f[:-4]] for f in sorted(os.listdir(d)) if f.endswith('.gml')], None))
SCRIPTS = ["scr_br_demo", "scr_br_tests"]
for s in SCRIPTS:
    write(os.path.join(G, 'scripts', s, s + '.yy'), script_yy(s))
write(os.path.join(G, 'rooms', 'rm_br_demo', 'rm_br_demo.yy'), room_yy('rm_br_demo', ['obj_br_app']))

res = [("ExtensionCore", "extensions/ExtensionCore/ExtensionCore.yy"), ("GMBreath", "extensions/GMBreath/GMBreath.yy")]
res += [(s, f"scripts/{s}/{s}.yy") for s in ["ExtensionCore_api", "ExtensionCore_exports", "GMBreath_API", "GMBreath_Tools"] + SCRIPTS]
res += [("obj_br_app", "objects/obj_br_app/obj_br_app.yy"), ("rm_br_demo", "rooms/rm_br_demo/rm_br_demo.yy")]
write(os.path.join(G, 'GMBreath.yyp'), project_yy('GMBreath', res, ['rm_br_demo']))
print('ok', len(res), 'resources')
