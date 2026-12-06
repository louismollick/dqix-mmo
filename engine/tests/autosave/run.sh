#!/bin/sh
# Auto-save (engine/runtime/autosave.c), natively and headless:
#   1. play: the quick saves the engine makes on its own, after loading,
#      after a battle and on a new map (a warp to Stornway); the card's slot 1
#      then is a sealed quick save on the spot the Hero stood, slot 0 (the
#      adventure log) untouched.
#   2. resume it from the title ("Load quick save data"): the Hero stands on
#      that spot, with the quick save's gold (the battle's, not slot 0's).
#   3. the prologue: a new game (a blank card, A through the story) quick-saves
#      as soon as the Hero can walk in the Observatory, before any church
#      save (slot 0 stays empty), and the title resumes it on that spot.
#   4. from there, through a door and back twice: each map's quick save waits
#      for its minimap to load, so the next door doesn't hang.
#
#   engine/tests/autosave/run.sh <rom.nds> <field.sav>
#
# The save: an adventure log saved on a field with monsters, e.g.
#   bun scripts/make-test-save.ts base.sav field.sav --place stornway-field
# (never in git). Uses engine/build/native/dqix (the Visit harness,
# tests/visit/run.sh, builds it). Prints ALL OK or what failed.
set -eu
ROM=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
SAVE=$(cd "$(dirname "$2")" && pwd)/$(basename "$2")
E=$(cd "$(dirname "$0")/../.." && pwd)
BIN=$E/build/native/dqix
[ -x "$BIN" ] || { echo "no $BIN: run engine/tests/visit/run.sh once (it builds it)"; exit 1; }
OUT=$E/build/autosave
rm -rf "$OUT"; mkdir -p "$OUT/play" "$OUT/resume" "$OUT/prologue" "$OUT/prologue-resume" "$OUT/prologue-doors"
TITLE="600:touch=128,160:4;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5"
fail=0

# 1. Load (close the priest's lines), a battle (fought with Up/Down/A: these exact
# presses win it; they stop once it's won, or the Hero walks into the next
# monster before the warp), then a warp to Stornway.
FIGHT=""; f=3300; while [ $f -le 4200 ]; do FIGHT="$FIGHT;$f:UP:4;$((f + 10)):DOWN:4;$((f + 20)):A:6"; f=$((f + 40)); done
cp "$SAVE" "$OUT/play/a.sav"
(cd "$OUT/play" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_AUTOSAVE_LOG=1 DQIX_BATTLE=3200 DQIX_WARP=5200,100 \
  DQIX_INPUT="600:touch=128,160:4;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1900:A:5;2000:A:5$FIGHT;5400:A:5;5500:A:5;5600:A:5;5700:A:5" \
  "$BIN" "$ROM" "$E/build/extract" 6200 1 a.sav 2> err.log > /dev/null || true)
grep "^autosave" "$OUT/play/err.log" || true
n=$(grep -c "^autosave.*quick save" "$OUT/play/err.log" || true)
[ "$n" -ge 3 ] || { echo "FAIL play: $n quick saves, wanted 3 (loading, after the battle, Stornway)"; fail=1; }

# What the card holds, and (2) where the resumed Hero stands.
cp "$OUT/play/a.sav" "$OUT/resume/a.sav"
(cd "$OUT/resume" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_RAMDUMP=.,2800 DQIX_INPUT="$TITLE" \
  "$BIN" "$ROM" "$E/build/extract" 2801 1 a.sav 2> err.log > /dev/null || true)
dumps=$(cd "$OUT/resume" && echo ram*.bin)   # (one variable, one reader: io.c's)
[ "$dumps" = ram002800.bin ] || { echo "FAIL resume: RAM dumps $dumps, wanted ram002800.bin alone"; fail=1; }

python3 - "$SAVE" "$OUT" <<'EOF' || fail=1
import struct, sys, zlib
base, out = open(sys.argv[1], 'rb').read(), sys.argv[2]
card = open(f'{out}/play/a.sav', 'rb').read()
def sealed(d, o):
    return all(struct.unpack_from('<I', d, o + at)[0] == zlib.crc32(d[o + a:o + b]) for at, a, b in ((16, 20, 36), (36, 40, 132), (132, 136, 28644)))
def ram(run):
    r = open(f'{out}/{run}/ram002800.bin', 'rb').read()
    gs = 0xF33D8
    hero = struct.unpack_from('<I', r, gs + 8 + 4 * struct.unpack_from('<I', r, gs + 0x3AC)[0])[0] - 0x02000000
    return struct.unpack_from('<H', r, 0xFB3F0)[0], struct.unpack_from('<3i', r, hero + 0x44), struct.unpack_from('<I', r, 0xF6D48)[0]
ok = True
def check(what, good):
    global ok
    print(('ok   ' if good else 'FAIL ') + what)
    ok = ok and good
check('slot 1 is a sealed quick save', card[0x8000 + 20] == 1 and sealed(card, 0x8000))
check('slot 0, the adventure log, is untouched', card[:0x8000] == base[:0x8000])
spot = struct.unpack_from('<H', card, 0x8000 + 27104)[0], struct.unpack_from('<3i', card, 0x8000 + 27104 + 4)
gold = struct.unpack_from('<I', card, 0x8000 + 11448)[0], struct.unpack_from('<I', card, 11448)[0]
print(f'     quick save: map {spot[0]} at {spot[1]}, gold {gold[0]} (adventure log: {gold[1]})')
check('the battle\'s gold is in the quick save', gold[0] > gold[1])
m, pos, g = ram('resume')
check(f'resumed on the spot: map {m} at {pos}, gold {g}', (m, pos, g) == (spot[0], spot[1], gold[0]))
sys.exit(0 if ok else 1)
EOF
# 3. The prologue, from a blank card (what a new Hero starts from: protocol emptyCard).
bun -e "import { emptyCard } from '$E/../packages/protocol/src/save'; await Bun.write('$OUT/prologue/a.sav', emptyCard())"
(cd "$OUT/prologue" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_AUTOSAVE_LOG=1 \
  DQIX_INPUT="600:touch=128,160:4;700:A:6@40*500" \
  "$BIN" "$ROM" "$E/build/extract" 21000 1 a.sav 2> err.log > /dev/null || true)
grep "^autosave" "$OUT/prologue/err.log" || { echo "FAIL prologue: no quick save"; fail=1; }
cp "$OUT/prologue/a.sav" "$OUT/prologue-resume/a.sav"; cp "$OUT/prologue/a.sav" "$OUT/prologue-doors/a.sav"
(cd "$OUT/prologue-resume" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_RAMDUMP=.,2800 DQIX_INPUT="$TITLE" \
  "$BIN" "$ROM" "$E/build/extract" 2801 1 a.sav 2> err.log > /dev/null || true)

python3 - "$OUT" <<'EOF' || fail=1
import struct, sys, zlib
out = sys.argv[1]
card = open(f'{out}/prologue/a.sav', 'rb').read()
def sealed(d, o):
    return all(struct.unpack_from('<I', d, o + at)[0] == zlib.crc32(d[o + a:o + b]) for at, a, b in ((16, 20, 36), (36, 40, 132), (132, 136, 28644)))
ok = True
def check(what, good):
    global ok
    print(('ok   ' if good else 'FAIL ') + what)
    ok = ok and good
check('prologue: slot 1 is a sealed quick save', card[0x8000 + 20] == 1 and card[0x8000 + 21] == 1 and sealed(card, 0x8000))
check('prologue: slot 0 has no adventure log yet', card[21] != 1)
spot = struct.unpack_from('<H', card, 0x8000 + 27104)[0], struct.unpack_from('<3i', card, 0x8000 + 27104 + 4)
r = open(f'{out}/prologue-resume/ram002800.bin', 'rb').read()
gs = 0xF33D8
hero = struct.unpack_from('<I', r, gs + 8 + 4 * struct.unpack_from('<I', r, gs + 0x3AC)[0])[0] - 0x02000000
m, pos = struct.unpack_from('<H', r, 0xFB3F0)[0], struct.unpack_from('<3i', r, hero + 0x44)
check(f'prologue: resumed on the spot, map {m} at {pos} (saved: map {spot[0]} at {spot[1]})', (m, pos) == spot)
sys.exit(0 if ok else 1)
EOF

# 4. From there into a room of the Observatory (map 4106), out (4105) and in
# again: each door's quick save comes as its map's minimap loads; made over the
# load, the next door waited for it on a black screen forever.
(cd "$OUT/prologue-doors" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_AUTOSAVE_LOG=1 DQIX_RAMDUMP=.,3399 \
  DQIX_INPUT="$TITLE;2000:UP:15;2020:LEFT:70;2100:UP:80;2300:RIGHT:40;2350:UP:60;2600:DOWN:90;2900:UP:72" \
  "$BIN" "$ROM" "$E/build/extract" 3400 1 a.sav 2> err.log > /dev/null || true)
maps=$(sed -n 's/^autosave.*quick save on map //p' "$OUT/prologue-doors/err.log" | tr '\n' ' ')
# (and the game ran to its end, in the room)
at=$(python3 -c "import struct,sys; print(struct.unpack_from('<H', open(sys.argv[1], 'rb').read(), 0xFB3F0)[0])" "$OUT/prologue-doors/ram003399.bin" 2>/dev/null || echo none)
[ "$maps" = "4105 4106 4105 4106 " ] && [ "$at" = 4106 ] && echo "ok   prologue: through a door and back twice, a quick save on each map" \
  || { echo "FAIL prologue: quick saves on maps $maps, wanted 4105 4106 4105 4106; on map $at at the end, wanted 4106 (stuck behind a door?)"; fail=1; }
[ $fail = 0 ] && echo "ALL OK" || { echo "FAILED"; exit 1; }
