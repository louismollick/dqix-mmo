#!/bin/sh
# Display capture is game state: the game reads what it captured back into its
# RAM (the Quester's Rest lounge draws each canvassed guest once with the 3D
# engine and captures it into a texture). So every copy of a console must
# capture the same pixels whatever draws its screen: in a Visit the player's
# own console runs Enhanced while the others' copies of it draw no 3D.
#
# Loads the lounge headless three ways and checks they capture the same pixels
# and leave the same main RAM, for both of the capture's source A modes: the
# game's own, the 3D alone; and the 2D picture with the 3D in it (DISPCAPCNT
# bit 24 cleared with DQIX_CAP_XOR, and BG0, the 3D's layer, switched on with
# DQIX_CAP_DISPCNT: the game has it off there):
#   software   the software renderer (Classic)
#   no3d       no 3D drawn (DQIX_NO3D: a Visit's hidden consoles)
#   enhanced   the composition Enhanced uses, the 3D left out of the 2D picture
#              for the GPU (DQIX_COMP_GL; no GPU here, and captures must not need one)
#
#   engine/tests/capture/run.sh <rom.nds> <save.sav>
#
# The save: standing in Lounge 1 of the Quester's Rest with a canvassed guest
# there (never in git). Uses engine/build/native/dqix (the Visit harness,
# tests/visit/run.sh, builds it). Prints ALL OK or what differs.
set -eu
ROM=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
SAVE=$(cd "$(dirname "$2")" && pwd)/$(basename "$2")
E=$(cd "$(dirname "$0")/../.." && pwd)
BIN=$E/build/native/dqix
[ -x "$BIN" ] || { echo "no $BIN: run engine/tests/visit/run.sh once (it builds it)"; exit 1; }
OUT=$E/build/capture
BOOT="600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5"
END=1600   # the capture is at about frame 1430; its pixels are in RAM by then
dump=ram$(printf %06d $END).bin   # (io.c's DQIX_RAMDUMP=dir,frame)
fail=0
for xor in 0 01000000; do
  [ "$xor" = 0 ] && bg0=0 || bg0=100
  for mode in software no3d enhanced; do
    d=$OUT/$xor-$mode; rm -rf "$d"; mkdir -p "$d"; cp "$SAVE" "$d/a.sav"
    # enhanced: GL composition with no CPU 3D except what a capture asks for, as on a GPU-rendered console
    case $mode in no3d) extra="DQIX_NO3D=1" ;; enhanced) extra="DQIX_NO3D=1 DQIX_COMP_GL=1" ;; *) extra="" ;; esac
    (cd "$d" && env $extra DQIX_CAP_XOR=$xor DQIX_CAP_DISPCNT=$bg0 DQIX_CAPLOG=1 DQIX_RAMDUMP=.,$END DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 \
      DQIX_INPUT="$BOOT" "$BIN" "$ROM" "$E/build/extract" $((END + 1)) 1 a.sav 2> err.log > /dev/null || true)
    grep "done" "$d/err.log" | sed 's/^capture c0 //' > "$d/captures.txt"
    [ -s "$d/captures.txt" ] || { echo "FAIL $xor $mode: no capture"; fail=1; }
  done
  for mode in no3d enhanced; do
    if ! cmp -s "$OUT/$xor-software/captures.txt" "$OUT/$xor-$mode/captures.txt"; then
      echo "FAIL source A $xor: $mode captured other pixels than software"; fail=1
    elif ! cmp -s "$OUT/$xor-software/$dump" "$OUT/$xor-$mode/$dump"; then
      echo "FAIL source A $xor: $mode's RAM differs from software's at frame $END"; fail=1
    fi
  done
  echo "source A ${xor} ($( [ "$xor" = 0 ] && echo "the game's: 3D alone" || echo "2D with the 3D" )): $(tr '\n' ' ' < "$OUT/$xor-software/captures.txt")"
done
[ $fail = 0 ] && echo "ALL OK" || { echo "FAILED"; exit 1; }
