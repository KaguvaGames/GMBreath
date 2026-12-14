#!/bin/bash
# The autotest on Linux with a microphone that is a file (PipeWire): never a real one. Inside the desktop session of the VM:
#   bash run_mic.sh <folder of the built game> <program> <wav of "core_test tape">
# It makes a virtual microphone, the system's default one while this runs, and plays the file into it over and over.
# PipeWire's virtual microphone sometimes stays silent (3 of 10 starts, GMMicrophone 2026-12-12): then run it again.
D=$1; P=$2; WAV=$3; LOG=~/.config/$P/gmbreath_autotest_log.txt
export XDG_RUNTIME_DIR=${XDG_RUNTIME_DIR:-/run/user/$(id -u)} DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/$(id -u)/bus
export DISPLAY=:0 XAUTHORITY=/run/user/$(id -u)/gdm/Xauthority
rm -f "$LOG"
pw-cli create-node adapter '{ factory.name=support.null-audio-sink node.name=gmbreath_test_mic node.description="Test Microphone" media.class=Audio/Source/Virtual object.linger=true audio.position=[MONO] }' >/dev/null
sleep 1
ID=$(pw-cli ls Node | awk '/^\s*id /{gsub(",","",$2);i=$2} /node.name = "gmbreath_test_mic"/{print i}')
LONG=$(mktemp --suffix=.wav)
python3 - "$WAV" "$LONG" <<'P'
import sys, wave
a = wave.open(sys.argv[1]); b = wave.open(sys.argv[2], 'wb'); d = a.readframes(a.getnframes())
b.setparams(a.getparams()); b.writeframes(d * 100)
P
pw-play -P '{ node.autoconnect=false node.name=gmbreath_player }' "$LONG" >/dev/null 2>&1 & PLAYER=$!
sleep 1.5
pw-link gmbreath_player:output_MONO gmbreath_test_mic:input_MONO || echo "the file is not linked to the microphone"
(cd "$D" && env GMBREATH_AUTOTEST=1 GMBREATH_MIC=1 "${@:4}" LD_LIBRARY_PATH="$D/assets:/opt/gmrunner-libs" timeout -k 5 400 "./$P" > ~/run/gmbreath_mic.runner.log 2>&1 </dev/null)
kill $PLAYER 2>/dev/null; rm -f "$LONG"
pw-cli destroy "$ID"
cat "$LOG"
