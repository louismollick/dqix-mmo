#!/bin/sh
# pics.c's narrow maps found in VRAM, without the game:
#   sh engine/tests/pics/run.sh
set -e
DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="$(mktemp "${TMPDIR:-/tmp}/dqix-pics-test.XXXXXX")"
trap 'rm -f "$BIN"' EXIT
cc -O1 -g -fsigned-char -I"$DIR/../../runtime" -w "$DIR/test.c" -o "$BIN"
"$BIN"
