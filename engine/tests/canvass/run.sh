#!/bin/sh
# Headless test of canvass.c: player B's guest card, made by the runtime, is
# checked in on player A's game, which then plays it as a canvassed guest.
#   tests/canvass/run.sh <rom.nds> <A.sav> <B.sav> [out dir]
# A and B: saves standing at Erinn's counter in the Quester's Rest lobby
# (continue -> lobby), B with another player ID and at least one cleared map.
# Frame timings fit saves made from rom/base.sav by scripts/make-test-save.ts
# --place qr (A without --player, so the Hero is Adenine; B with --player 1).
# Needs the headless build (docs/TECHNICAL.md "Running it headless"):
#   DQIX=./dqix EXTRACT=<extract/usa> (defaults below), python3.
#   1. B's card: DQIX_CANVASS_CARD, once B is in the Quester's Rest.
#   2. A, injecting B's card, A's own and B's again (both skipped), walks
#      into lounge 1 and talks to B: B's message, then B's map.
#   3. A, injecting B's card, opens Erinn's guest list.
set -e
ROM=$(realpath "$1"); SAVE_A=$(realpath "$2"); SAVE_B=$(realpath "$3")
cd "$(dirname "$0")/../.."
DQIX=$(realpath "${DQIX:-./dqix}"); EXTRACT=$(realpath "${EXTRACT:-build/extract}")
OUT=${4:-${TMPDIR:-/tmp}/canvass.$$}; mkdir -p "$OUT"; OUT=$(realpath "$OUT")
BOOT="600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5"

run() {  # dir frames save input [env...]
    d=$OUT/$1; n=$2; s=$3; in=$4; shift 4
    rm -rf "$d"; mkdir -p "$d/dump" "$d/ram"; cp "$s" "$d/game.sav"
    (cd "$d" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_INPUT="$in" "$@" \
        "$DQIX" "$ROM" "$EXTRACT" "$n" 2 game.sav > out.log 2> err.log) || true
    grep "canvass:" "$d/err.log" || true
}
echo "--- 1. B's card"
run b 2600 "$SAVE_B" "$BOOT" DQIX_CANVASS_CARD="$OUT/b.card"
echo "--- 2. A: B checks in, A walks into the lounge and talks to B"
TALK=""; for f in 2850 3050 3250 3450 3650; do TALK="$TALK;$f:A:5"; done
run lounge 3800 "$SAVE_A" "$BOOT;2400:LEFT:300;2720:UP:40;2780:UP:12$TALK" \
    DQIX_CANVASS_CARD="$OUT/a.card" DQIX_CANVASS_INJECT="$OUT/b.card,$OUT/a.card,$OUT/b.card" \
    DQIX_DUMP=dump,1 DQIX_DUMP_AT=2700,3450,3650 DQIX_RAMDUMP=ram,2400,3790
echo "--- 3. A: Erinn's guest list"
run book 4100 "$SAVE_A" "$BOOT;2500:UP:30;2700:A:5;2900:A:5;3050:DOWN:4;3120:DOWN:4;3200:A:5;3500:A:5;3800:A:5" \
    DQIX_CANVASS_INJECT="$OUT/b.card" DQIX_DUMP=dump,1 DQIX_DUMP_AT=4000

python3 - "$OUT" <<'EOF'
import sys
o = sys.argv[1]
b = open(o + "/b.card", "rb").read(); a = open(o + "/a.card", "rb").read()
before = open(o + "/lounge/ram/ram002400.bin", "rb").read(); after = open(o + "/lounge/ram/ram003790.bin", "rb").read()
GUESTS, MAPS, COUNT = 0xFBC30, 0xF98CE, 0xF98CC
n = before[COUNT]
guest = after[GUESTS:GUESTS + 232]
ids = [after[GUESTS + 232 * k + 20:GUESTS + 232 * k + 26] for k in range(30)]
checks = [
    ("cards are 232 bytes", len(a) == len(b) == 232),
    ("B's card shares a map, reset to undiscovered", b[11] & 0x80 and b[80] & 7 == 1),
    ("B is guest 0", guest[20:26] == b[20:26]),
    ("A's own card and B's second card were not checked in", ids.count(b[20:26]) == 1 and a[20:26] not in ids),
    ("guest counters 1 and 1", after[0xFD764:0xFD76C] == bytes([1, 0, 0, 0, 1, 0, 0, 0])),
    ("B handed over their map", after[COUNT] == n + 1 and after[MAPS + 28 * n:MAPS + 28 * (n + 1)] == b[80:108]),
    ("B no longer holds a map", not guest[11] & 0x80),
]
ok = True
for what, good in checks:
    print(("ok   " if good else "FAIL ") + what); ok = ok and good
print("frames: %s/lounge/dump/f002700.ppm (B in lounge 1), f003450.ppm (B's message), f003650.ppm (the map), %s/book/dump/f004000.ppm (guest list)" % (o, o))
print("ALL OK" if ok else "FAILED"); sys.exit(0 if ok else 1)
EOF
