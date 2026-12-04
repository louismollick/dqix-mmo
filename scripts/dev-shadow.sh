#!/bin/sh
# The shadow host for `bun run dev`: the server's copy of every game played
# locally (docs/adr/0006-server-shadow.md, 0007), on :8790 with the local
# server's secret. It builds the game from your ROM in the main checkout's
# rom/ (AGENTS.md) the first time, and again after the engine changes: restart
# `bun run dev` then (until it is, a game says it runs another version).
set -eu
rom=$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")/rom/dqix.nds
if [ ! -f "$rom" ]; then
  echo "dev shadow: no $rom. Every game needs the server's copy: put the USA ROM there (AGENTS.md)." >&2
  exit 1
fi
cd "$(dirname "$0")/../apps/shadow"
SHADOW_API=${SHADOW_API:-http://localhost:8787} SHADOW_SECRET=dev DQIX_ROM="$rom" \
  DQIX_DATA=../../engine/build/shadow-dev exec bun src/main.ts
