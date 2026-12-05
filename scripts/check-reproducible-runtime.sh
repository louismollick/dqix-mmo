#!/bin/bash
# Compiles the browser runtime twice, a few seconds apart, and fails if the
# objects differ. The toolchain bundle's version is a hash of its files
# (build-toolchain-bundle.sh) and each player's browser keeps the game it
# built under that version, so a runtime that compiles differently each time
# (a __TIME__ stamp) makes every deploy rebuild every player's game.
#
#   scripts/check-reproducible-runtime.sh   # needs scripts/setup-toolchain.sh once
set -euo pipefail
# shellcheck source=web-env.sh
source "$(dirname "$0")/web-env.sh"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
cd "$ROOT/engine"
compile() { make -f build.mk -j"$NPROC" "${WEB_MAKE[@]}" OBJ="$TMP/$1" runtime-objs >"$TMP/$1.log" 2>&1 || { cat "$TMP/$1.log"; exit 1; }; }
compile a
sleep 2 # (__TIME__ counts seconds)
compile b
differ=$(cd "$TMP/a" && find . -name '*.o' | sort | while read -r f; do cmp -s "$f" "$TMP/b/$f" || echo "$f"; done)
if [ -n "$differ" ]; then
  echo "The runtime compiles differently each time, so each build is a new toolchain version:" >&2
  echo "$differ" | sed 's/^/  /' >&2
  echo "Look for __DATE__/__TIME__ or a path in those files (web-env.sh sets SOURCE_DATE_EPOCH)." >&2
  exit 1
fi
echo "runtime: reproducible ($(cd "$TMP/a" && find . -name '*.o' | wc -l | tr -d ' ') objects)"
