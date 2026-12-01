#!/bin/sh
# Headless test of ghost.c's looks: Ghosts are drawn in their own looks, with
# a party of 1 and a full party of 4, and the game never sees them. Runs the
# same input with and without Ghosts and compares what the game keeps (the
# object table, the party's records, the save it writes).
#   tests/ghosts/run.sh <rom.nds> <save.sav> [out dir]
# save.sav: DQIX/editor's demo save (USA, Adenine, saved at Stornway's church;
# the canvass test's qr-adenine.sav is it too). The test makes copies with a
# party of 1 and of 4 (no free slot): at the church (map 109) and in Western
# Stornway (map 20002, a field with monsters). Frame timings are for that save.
# Needs the headless build (docs/TECHNICAL.md "Running it headless"):
#   DQIX=./dqix EXTRACT=<extract/usa> (defaults below), python3.
#   1. Church, with Ghosts coming once the Hero can walk, party of 1 and of
#      4: two looks are built, one naming items that don't exist (built once,
#      never again) and one with an item of the wrong kind (never built). The
#      auto-save on arriving falls due during the first build and waits for it
#      (a quick save overwrites the part files a build is loading:
#      autosave.c). Then the Hero saves at the priest.
#   2. The same without Ghosts: the same object table and party records while
#      the looks are built, and the same save.
#   3. Field, with and without Ghosts, party of 1 and of 4: the Hero walks
#      into a monster and fights. In the battle the object table and records
#      are the same; the looks are kept through it (nothing built again).
#   4. Door, party of 1 and of 4, with and without Ghosts: the Hero walks out
#      of the church while a look is being built: the new Map loads, both
#      looks are built there, and the object table and party records are as
#      without Ghosts.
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
# They come at frame 1830, once the Hero can walk: at the church the first
# look is still being built when the auto-save on arriving falls due.
GHOSTS="1.5,0,$L,1830;-1.5,0,$N,1830;0,1.8,$X,1830;0,-1.8,$W,1830"

# A copy of the save with a party of 1 on another map (both slots; the
# layout and checksums as FabLrc/dq9-rust's docs/re/save.md).
python3 - "$SAVE" "$OUT" <<'EOF'
import sys, struct, zlib
d0 = open(sys.argv[1], "rb").read()
for name, place, party in (("church", 109, 1), ("field", 20002, 1), ("church4", 109, 4), ("field4", 20002, 4)):
    d = bytearray(d0)
    for o in (0, 0x8000):
        d[o + 7577] = party                               # party size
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
DOOR="$BOOT;1830:DOWN:400"                                      # out of the church
DOOR_GHOSTS="1.5,0,$L,1940;-1.5,0,$N,1940"                      # building as the Hero reaches the door
FIGHT="$BOOT;2600:UP:400;3000:LEFT:300"                         # into a funghoul
for f in $(seq 3600 40 5200); do FIGHT="$FIGHT;$f:UP:4;$((f+10)):DOWN:4;$((f+20)):A:6"; done
for p in "" 4; do
    echo "--- 1, 2. Church, party of ${p:-1}"
    run church$p 3800 "$OUT/church$p.sav" "$SAVE_AT" DQIX_GHOSTS_TEST="$GHOSTS" DQIX_AUTOSAVE_LOG=1 DQIX_DUMP=dump,1 DQIX_DUMP_AT=2400 DQIX_RAMDUMP=ram,2400 &
    run church${p}0 3800 "$OUT/church$p.sav" "$SAVE_AT" DQIX_AUTOSAVE_LOG=1 DQIX_RAMDUMP=ram,2400 &
    wait
    echo "--- 3. Field, party of ${p:-1}"
    run field$p 6000 "$OUT/field$p.sav" "$FIGHT" DQIX_GHOSTS_TEST="$GHOSTS" DQIX_DUMP=dump,1 DQIX_DUMP_AT=2900,3500,5900 DQIX_RAMDUMP=ram,3500 &
    run field${p}0 6000 "$OUT/field$p.sav" "$FIGHT" DQIX_RAMDUMP=ram,3500 &
    echo "--- 4. Door, party of ${p:-1}"
    run door$p 2600 "$OUT/church$p.sav" "$DOOR" DQIX_GHOSTS_TEST="$DOOR_GHOSTS" DQIX_DUMP=dump,1 DQIX_DUMP_AT=2590 DQIX_RAMDUMP=ram,2590 &
    run door${p}0 2600 "$OUT/church$p.sav" "$DOOR" DQIX_RAMDUMP=ram,2590 &
    wait
done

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
def same(a, b, battle=False):
    a, b = bytearray(a), bytearray(b)
    if battle:   # the fight's own numbers (+0x1C, +0x94 of each record) can differ: the Ghosts' builds take game time, so it goes a little differently
        for k in range(4):
            for f in (0x1C, 0x94): a[GS + 0x474 + 0x964 * k + f:GS + 0x478 + 0x964 * k + f] = b[GS + 0x474 + 0x964 * k + f:GS + 0x478 + 0x964 * k + f]
    return all(a[GS + x:GS + x + n] == b[GS + x:GS + x + n] for x, n in ((8, 4 * 0xE9), (0x474, 4 * 0x964)))
def door_ok(run):
    lines = log(run)
    gone = [int(re.search(r"\[f(\d+)\]", l).group(1)) for l in lines if "dropped: a new field" in l]
    in_flight = bool(gone) and any(a < gone[0] <= b for a, b in builds(lines))   # a look still building when the Map changed
    return in_flight and not any("FATAL" in l for l in open("%s/%s/err.log" % (o, run))) \
        and all(any(f > gone[0] for f in built(lines, k)) for k in (L, N)) \
        and same(ram(run, 2590), ram(run + "0", 2590))
def autosaves(run): return [int(m.group(1)) for l in open("%s/%s/err.log" % (o, run)) for m in [re.match(r"autosave f(\d+): quick save", l)] if m]
checks = []
for p in ("", "4"):
    church, field = log("church" + p), log("field" + p)
    saved = open(o + "/church%s/game.sav" % p, "rb").read()
    due = (autosaves("church%s0" % p) or [-1])[0]                 # when it goes without Ghosts
    during = [(f, t) for f, t in builds(church) if f <= due < t]   # a look being built then
    n = "party of %s: " % (p or "1")
    checks += [
        (n + "church: both looks built", built(church, L) and built(church, N)),
        (n + "church: the look naming no items was tried once", sum("building look " + X in l for l in church) == 1
            and any(X in l and "made no model" in l for l in church)),
        (n + "church: the wrong-kind look never built", not any(W in l for l in church)),
        (n + "church: the auto-save, due while a look was built, waited for it", bool(during and autosaves("church" + p)
            and autosaves("church" + p)[0] >= during[0][1]
            and not any(f <= a < t for a in autosaves("church" + p) for f, t in builds(church)))),
        (n + "church: object table and party records as without Ghosts", same(ram("church" + p, 2400), ram("church%s0" % p, 2400))),
        (n + "church: the game saved", saved != open(o + "/church%s.sav" % p, "rb").read()),
        (n + "church: the same save as without Ghosts", saved == open(o + "/church%s0/game.sav" % p, "rb").read()),
        (n + "field: in battle, object table and party records as without Ghosts", same(ram("field" + p, 3500), ram("field%s0" % p, 3500), battle=True)),
        (n + "door: a look being built as the Map changed, both built on the new one, the party as without Ghosts", door_ok("door" + p)),
        (n + "field: both looks built once, kept through the battle", len(built(field, L)) == 1 and len(built(field, N)) == 1
            and not any("dropped" in l and X not in l for l in field)),
    ]
ok = True
for what, good in checks:
    print(("ok   " if good else "FAIL ") + what); ok = ok and bool(good)
print("frames: %s/church{,4}/dump/f002400.ppm (the looks), %s/field{,4}/dump/f003500.ppm (the battle), f005900.ppm (after), %s/door{,4}/dump/f002590.ppm (the new Map)" % (o, o, o))
print("ALL OK" if ok else "FAILED"); sys.exit(0 if ok else 1)
EOF
