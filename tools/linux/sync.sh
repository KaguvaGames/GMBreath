#!/bin/bash
# Copies the repo's sources (no build outputs) from this laptop to the Ubuntu VM (~/Github/GMBreath).
# sync.sh core copies only the C++ sources and the tests.
set -e
cd "$(dirname "$0")/../../.."
FROM=GMBreath
[ "$1" = core ] && FROM="GMBreath/tests GMBreath/source/GMBreath_gml/extensions/GMBreath/source/src"
tar cf - --exclude=out --exclude='_work*' --exclude='*.dll' --exclude='*.dylib' --exclude='*.so' --exclude='*.zip' \
  --exclude='*.xcframework' --exclude='*.wasm' --exclude=.git $FROM | ssh ubuntuvm 'mkdir -p ~/Github && cd ~/Github && tar xf -' 2>/dev/null
