#!/bin/bash
# Compiles and runs the tests of the recogniser without GameMaker. On any machine with clang: bash tests/run.sh [arguments]
cd "$(dirname "$0")" || exit 1
C=../source/GMBreath_gml/extensions/GMBreath/source/src/core; O=${TMPDIR:-/tmp}/gmbreath_core_test
[ -n "$SAN" ] && F="-fsanitize=address,undefined -g"
${CXX:-clang++} -std=c++17 -O2 $F -Wall -Wextra -Wconversion -Wno-sign-conversion -I$C $C/*.cpp core_test.cpp -o "$O" && "$O" "$@"
