#!/bin/sh
# The shadow (engine/runtime/journal.c, apps/shadow), natively and headless:
#   1. play: a session on a field with Ghosts beside the Hero, a battle and the
#      auto-saves it makes, recorded into a journal (DQIX_JOURNAL_OUT);
#   2. check: the shadow (DQIX_SHADOW=1, no picture or sound) replays the
#      journal from the same save: every fingerprint must agree, and the last
#      save it reports must be the card the game wrote;
#   3. cheat: the same session with a word of RAM written directly (the gold,
#      as a browser devtools edit would) after the boot: the shadow must report a
#      mismatch at the next fingerprint.
#
#   engine/tests/shadow/run.sh <rom.nds> <field.sav>
#
# The save: an adventure log saved on a field with monsters (as tests/autosave's), e.g.
#   bun scripts/make-test-save.ts base.sav field.sav --place stornway-field
# (never in git). Uses engine/build/native/dqix (tests/visit/run.sh builds it)
# for both copies; DQIX_SHADOW_BIN=path checks with another build (the shadow's,
# CFLAGS=-DRECOMP_FAST_MEM, as apps/shadow builds it).
# Prints ALL OK or what failed.
set -eu
ROM=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
SAVE=$(cd "$(dirname "$2")" && pwd)/$(basename "$2")
E=$(cd "$(dirname "$0")/../.." && pwd)
BIN=${DQIX:-$E/build/native/dqix}
[ -x "$BIN" ] || { echo "no $BIN: run engine/tests/visit/run.sh once (it builds it)"; exit 1; }
CHECKER=${DQIX_SHADOW_BIN:-$BIN}
OUT=$E/build/shadow-test
rm -rf "$OUT"; mkdir -p "$OUT/play" "$OUT/check" "$OUT/cheat" "$OUT/cheat-check"

L=7a33673f3c232d23b23b25439c2f304e1252504613515037b80eb40e   # Ghosts in their own looks (tests/ghosts)
N=cf32573f3c232823ffffe042ffff244effffffff3a03b73600100010
FIGHT=""; f=3300; while [ $f -le 4600 ]; do FIGHT="$FIGHT;$f:UP:4;$((f + 10)):DOWN:4;$((f + 20)):A:6"; f=$((f + 40)); done
INPUT="600:touch=128,160:4;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1900:A:5;2000:A:5$FIGHT;4800:LEFT:200;5100:UP:300"
FRAMES=5600
# What both copies share: the clock, a Visit's wide culling side, the built-in
# Wi-Fi on a DQVC week (as the site runs both: protocol dqvc.ts), and the test's
# own engine hooks (a monster put in front of the Hero, the same in both).
SHARED="DQIX_RTC=1760000000 DQIX_UTC_OFFSET=0 DQIX_WIDE_CULL=43 DQIX_ONLINE=builtin DQIX_DQVC_WEEK=854 DQIX_NO_SETTINGS=1 DQIX_BATTLE=3200"

play() {   # dir [env...]: the player's game, recording
    d=$OUT/$1; shift; cp "$SAVE" "$d/a.sav"
    (cd "$d" && env $SHARED DQIX_JOURNAL_OUT=journal.bin DQIX_INPUT="$INPUT" DQIX_GHOSTS_TEST="1.5,0,$L;-1.5,0,$N" "$@" \
        "$BIN" "$ROM" "$E/build/extract" $FRAMES 1 a.sav 2> err.log > /dev/null || true)
}
check() {  # dir journal-dir: the shadow, from the same save
    d=$OUT/$1; cp "$SAVE" "$d/a.sav"
    (cd "$d" && env $SHARED DQIX_SHADOW=1 DQIX_JOURNAL_IN="$OUT/$2/journal.bin" \
        "$CHECKER" "$ROM" "$E/build/extract" $((FRAMES + 100)) 1 a.sav 2> err.log > report.txt || true)
}
play play; check check play
play cheat DQIX_CHEAT=2500:020F6D48:99999
check cheat-check cheat

python3 - "$OUT" <<'PY' || exit 1
import base64, sys
out = sys.argv[1]
def report(d):
    lines = open(f'{out}/{d}/report.txt').read().splitlines()
    return [l.split(' ', 2) for l in lines]
ok = True
def expect(what, good):
    global ok
    print(('ok   ' if good else 'FAIL ') + what)
    ok = ok and good
r = report('check')
agree = [int(l[1]) for l in r if l[0] == 'ok']
expect(f'honest session: {len(agree)} fingerprints agree, none differ', len(agree) >= 40 and not any(l[0] in ('mismatch', 'error') for l in r))
saves = [l for l in r if l[0] == 'save']
card = open(f'{out}/play/a.sav', 'rb').read()
expect(f'honest session: {len(saves)} saves reported, the last is the card the game wrote', len(saves) >= 1 and base64.b64decode(saves[-1][2]) == card)
expect('honest session: the shadow ran to the journal\'s end', r[-1][0] == 'end')
r = report('cheat-check')
bad = [int(l[1]) for l in r if l[0] == 'mismatch']
expect(f'cheat at frame 2500: the shadow reports a mismatch at frame {bad[0] if bad else None}', bool(bad) and 2500 < bad[0] <= 2620)
expect('cheat: every fingerprint before it agrees', all(int(l[1]) < 2500 for l in r if l[0] == 'ok') and bool([l for l in r if l[0] == 'ok']))
print('ALL OK' if ok else 'FAILED')
sys.exit(0 if ok else 1)
PY
