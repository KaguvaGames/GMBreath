#!/bin/bash
# On the Mac: its voices say the vowels into files (nothing is played); how often is each vowel right?
#   bash tools/mac/real_voices.sh [make]
D=~/br_vow; T=${TMPDIR:-/tmp}/gmbreath_core_test; mkdir -p $D; cd $D || exit 1
if [ "$1" = make ]; then
  while IFS='|' read -r v a e i o u; do # people's voices, recorded by Apple
    for l in a e i o u; do
      w=${!l}
      say -v "$v" -r 110 -o x.aiff "$w. $w. $w." && afconvert -f WAVE -d LEI16@48000 -c 1 x.aiff "$l-$v.wav"
    done
  done <<'V'
Mónica|papá, papá|bebé, bebé|pipí, pipí|popó, popó|bubú, pupú
Paulina|papá, papá|bebé, bebé|pipí, pipí|popó, popó|bubú, pupú
Alice|papà, papà|pepè, bebè|pipì, pipì|popò, popò|pupù, bubù
Luciana|papá, papá|pepé, bebé|pipi, pipi|popó, popó|pupu, bubu
Joana|papá, papá|pepé, bebé|pipi, pipi|popó, popó|pupu, bubu
Kyoko|パパー、パパー|ペペー、ペペー|ピピー、ピピー|ポポー、ポポー|ププー、ププー
Thomas|papa, papa|pèpe, bête|pipi, pipi|pop, bop|poupou, boubou
Anna|Papa, Papa|Bett, Pepp|Biene, Piep|Pott, Popp|du, Puh
Daniel|pa, pa, bar|bet, pep|bee, pea|paw, bought|boo, poo
Karen|pa, pa, bar|bet, pep|bee, pea|paw, bought|boo, poo
V
  rm -f x.aiff
fi
VOWELS=1 $T wav *.wav
