#!/bin/sh
# Headless test of ghost.c's looks: Ghosts are drawn in their own looks, and
# the game never sees them. Runs the same input with and without Ghosts and
# compares what the game keeps (the object table, the party's records, the
# save it writes).
#   tests/ghosts/run.sh <rom.nds> <save.sav> [out dir]
# save.sav: DQIX/editor's demo save (USA, Adenine, saved at Stornway's church;
# the canvass test's qr-adenine.sav is it too). The test makes two copies
# with a party of 1 (3 free slots): one at the church (map 109), one in
# Western Stornway (map 20002, a field with monsters). Frame timings are for
# that save.
# Needs the headless build (docs/TECHNICAL.md "Running it headless"):
#   DQIX=./dqix EXTRACT=<extract/usa> (defaults below), python3.
#   1. Church, with Ghosts coming once the Hero can walk: two looks are
#      built, one naming items that don't exist (built once, never again) and
#      one with an item of the wrong kind (never built). The auto-save on
#      arriving falls due during the first build and waits for it (a quick
#      save overwrites the part files a build is loading: autosave.c). Then
#      the Hero saves at the priest.
#   2. The same without Ghosts: the same object table and party records while
#      the looks are built, and the same save.
#   3. Field, with and without Ghosts: the Hero walks into a monster and
#      fights. In the battle the object table and records are the same;
#      the looks are given up when it starts and built again after it.
set -e
ROM=$(realpath "$1"); SAVE=$(realpath "$2")
cd "$(dirname "$0")/../.."
DQIX=$(realpath "${DQIX:-./dqix}"); EXTRACT=$(realpath "${EXTRACT:-build/extract}")
OUT=${3:-${TMPDIR:-/tmp}/ghosts.$$}; mkdir -p "$OUT"; OUT=$(realpath "$OUT")
BOOT="600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5"
L=7a33673f3c232d23b23b25439c2f304e1252504613515037b80eb40e   # red hood
N=cf32573f3c232823ffffe042ffff244effffffff3a03b73600100010   # pink hair
X=af366742492335237f3e4f46c7320752ef55374a7e09973a00180008   # the last id of each kind: some name no item
W=803ec8323c232823b0366842e02e384a085250460000b03600100010   # legs where the torso goes
GHOSTS="1.5,0,$L;-1.5,0,$N;0,1.8,$X;0,-1.8,$W"
# At the church they come at frame 1830, once the Hero can walk: the first
# look is still being built when the auto-save on arriving falls due.
CHURCH_GHOSTS="1.5,0,$L,1830;-1.5,0,$N,1830;0,1.8,$X,1830;0,-1.8,$W,1830"

# A copy of the save with a party of 1 on another map (both slots; the
# layout and checksums as FabLrc/dq9-rust's docs/re/save.md).
python3 - "$SAVE" "$OUT" <<'EOF'
import sys, struct, zlib
d0 = open(sys.argv[1], "rb").read()
for name, place in (("church", 109), ("field", 20002)):
    d = bytearray(d0)
    for o in (0, 0x8000):
        d[o + 7577] = 1                                   # party size
        struct.pack_into("<H", d, o + 11476, place)       # map
        for at, a, b in ((16, 20, 36), (36, 40, 132), (132, 136, 28644)):
            struct.pack_into("<I", d, o + at, zlib.crc32(d[o + a:o + b]) & 0xFFFFFFFF)
    open("%s/%s.sav" % (sys.argv[2], name), "wb").write(d)
EOF

run() {  # dir frames save input [env...]
    d=$OUT/$1; n=$2; s=$3; in=$4; shift 4
    rm -rf "$d"; mkdir -p "$d/dump" "$d/ram"; cp "$s" "$d/game.sav"
    (cd "$d" && env DQIX_RTC=1760000000 DQIX_NO_SETTINGS=1 DQIX_INPUT="$in" DQIX_GHOST_LOG=1 "$@" \
        "$DQIX" "$ROM" "$EXTRACT" "$n" 2 game.sav > out.log 2> err.log) || true
}
SAVE_AT="$BOOT;2600:A:5;2800:A:5;3000:A:5;3200:A:5"            # the priest: Confession, Yes
FIGHT="$BOOT;2600:UP:400;3000:LEFT:300"                         # into a funghoul
for f in $(seq 3600 40 5200); do FIGHT="$FIGHT;$f:UP:4;$((f+10)):DOWN:4;$((f+20)):A:6"; done
echo "--- 1, 2. Church"
run church 3800 "$OUT/church.sav" "$SAVE_AT" DQIX_GHOSTS_TEST="$CHURCH_GHOSTS" DQIX_AUTOSAVE_LOG=1 DQIX_DUMP=dump,1 DQIX_DUMP_AT=2400 DQIX_RAMDUMP=ram,2400 &
run church0 3800 "$OUT/church.sav" "$SAVE_AT" DQIX_AUTOSAVE_LOG=1 DQIX_RAMDUMP=ram,2400 &
wait
echo "--- 3. Field"
run field 6000 "$OUT/field.sav" "$FIGHT" DQIX_GHOSTS_TEST="$GHOSTS" DQIX_DUMP=dump,1 DQIX_DUMP_AT=2900,3500,5900 DQIX_RAMDUMP=ram,3500 &
run field0 6000 "$OUT/field.sav" "$FIGHT" DQIX_RAMDUMP=ram,3500 &
wait

python3 - "$OUT" "$L" "$N" "$X" "$W" <<'EOF'
import sys, re
o, L, N, X, W = sys.argv[1:]
log = lambda run: [l for l in open("%s/%s/err.log" % (o, run)) if "ghost:" in l]
def built(lines, look): return [int(re.search(r"\[f(\d+)\]", l).group(1)) for l in lines if "look %s built" % look in l]
def builds(lines):  # (from, to) frames of each look's build
    out = []
    for i, l in enumerate(lines):
        m = re.search(r"\[f(\d+)\] ghost: building look (\w+)", l)
        if m:
            end = next((int(re.search(r"\[f(\d+)\]", k).group(1)) for k in lines[i + 1:] if "look %s " % m.group(2) in k), 1 << 30)
            out.append((int(m.group(1)), end))
    return out
def ram(run, f): return open("%s/%s/ram/ram%06d.bin" % (o, run, f), "rb").read()
GS = 0x0F33D8
def same(a, b): return all(a[GS + x:GS + x + n] == b[GS + x:GS + x + n] for x, n in ((8, 4 * 0xE9), (0x474, 4 * 0x964)))
church, field = log("church"), log("field")
def autosaves(run): return [int(m.group(1)) for l in open("%s/%s/err.log" % (o, run)) for m in [re.match(r"autosave f(\d+): quick save", l)] if m]
due = (autosaves("church0") or [-1])[0]                     # when it goes without Ghosts
during = [(a, b) for a, b in builds(church) if a <= due < b]   # a look being built then
saved = open(o + "/church/game.sav", "rb").read()
checks = [
    ("church: both looks built", built(church, L) and built(church, N)),
    ("church: the look naming no items was tried once", sum("building look " + X in l for l in church) == 1
        and any(X in l and "made no model" in l for l in church)),
    ("church: the wrong-kind look never built", not any(W in l for l in church)),
    ("church: the auto-save, due while a look was built, waited for it", during and autosaves("church")
        and autosaves("church")[0] >= during[0][1]
        and not any(a <= f < b for f in autosaves("church") for a, b in builds(church))),
    ("church: object table and party records as without Ghosts", same(ram("church", 2400), ram("church0", 2400))),
    ("church: the game saved", saved != open(o + "/church.sav", "rb").read()),
    ("church: the same save as without Ghosts", saved == open(o + "/church0/game.sav", "rb").read()),
    ("field: in battle, object table and party records as without Ghosts", same(ram("field", 3500), ram("field0", 3500))),
    ("field: looks given up when the battle starts", any("isn't free to walk" in l for l in field)),
    ("field: and built again after it", any(f > 3600 for f in built(field, L))),
]
ok = True
for what, good in checks:
    print(("ok   " if good else "FAIL ") + what); ok = ok and bool(good)
print("frames: %s/church/dump/f002400.ppm (the looks), %s/field/dump/f003500.ppm (the battle), f005900.ppm (after)" % (o, o))
print("ALL OK" if ok else "FAILED"); sys.exit(0 if ok else 1)
EOF
