#!/bin/sh
# gpu2d.c + text_hd.c HD-text tag/span invariants, without the game:
#   sh engine/tests/gpu2d/run.sh
set -e
DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="$(mktemp "${TMPDIR:-/tmp}/dqix-gpu2d-test.XXXXXX")"
trap 'rm -f "$BIN"' EXIT
cc -O1 -g -fsigned-char -I"$DIR/../../runtime" -w "$DIR/test.c" -o "$BIN"
"$BIN"
