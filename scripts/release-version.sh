#!/bin/sh
set -eu
if [ -n "$(git status --porcelain --untracked-files=all)" ]; then
  echo "Deploy checks and staging require a clean Git tree" >&2
  exit 1
fi
git rev-parse HEAD^{tree}
if [ "${1:-}" = --tree ]; then exit 0; fi
shasum -a 256 game/build/game.wasm game/build/game.json
if [ "${1:-}" = --rules ]; then
  shasum -a 256 world/build/rules.wasm world/build/rules.json
fi
