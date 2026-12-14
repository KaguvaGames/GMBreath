#!/bin/bash
# Compiles the extension to WebAssembly on the Mac (emsdk 4.0.15) and makes GMBreath.js here. From the laptop, Git Bash.
set -e
cd "$(dirname "$0")/../.."
bash tools/mac/sync_to_mac.sh
ssh macmini "~/tools/heavy.sh bash -s" <<'R'
set -e -o pipefail
source ~/tools/emsdk/emsdk_env.sh >/dev/null 2>&1
S=~/Github/GMBreath/source/GMBreath_gml/extensions/GMBreath/source; O=/tmp/gmbreath_wasm; rm -rf $O; mkdir -p $O; cd $O
INC="-I$S -I$S/src -I$S/src/native -I$S/src/core -I$S/src/host -I$S/code_gen"
F="-O3 -DNDEBUG -fno-exceptions -fvisibility=hidden -ffunction-sections -fdata-sections"
export INC F
ls $S/src/core/*.cpp $S/src/host/*.cpp $S/src/native/*.cpp $S/code_gen/native/*.cpp $S/code_gen/core/*.cpp \
  | xargs -P 4 -I{} sh -c 'em++ -std=c++17 $F -fno-rtti -Wall -Wextra $INC -c $1 -o $(basename $1).o' _ {}
EXPORTS=$(grep -o '__EXT_NATIVE__[A-Za-z0-9_]*' $S/code_gen/native/GMBreathInternal_exports.h | sort -u | sed 's/^/,_/' | tr -d '\n')
em++ $F *.o -o GMBreath.wasm -sSTANDALONE_WASM --no-entry -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=2MB -sSTACK_SIZE=256KB \
  -sEXPORTED_FUNCTIONS=_malloc,_free$EXPORTS -sERROR_ON_UNDEFINED_SYMBOLS=1 -sFILESYSTEM=0 -Wl,--gc-sections
ls -la GMBreath.wasm
R
mkdir -p _work/web
scp -q macmini:/tmp/gmbreath_wasm/GMBreath.wasm _work/web/
python tools/web/make_web.py _work/web/GMBreath.wasm
python tools/web/make_web.py --yy
