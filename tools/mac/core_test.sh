#!/bin/bash
# From the laptop: sends the recogniser to the Mac and tests it there
cd "$(dirname "$0")/../.."; S=source/GMBreath_gml/extensions/GMBreath/source/src/core
tar cf - tests $S | ssh macmini 'mkdir -p ~/Github/GMBreath && cd ~/Github/GMBreath && rm -rf '$S' && tar xf -' && ssh macmini "SAN=$SAN bash ~/Github/GMBreath/tests/run.sh $*"
