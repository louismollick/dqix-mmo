#!/bin/sh
set -eu
[ "$#" -eq 0 ] || { echo "Deploy checks require all private comparisons" >&2; exit 1; }

fixtures="${DQIX_FIXTURES:-$HOME/.local/share/dqix-mmo-next/fixtures}"
export DQIX_BATTLE_TRIAL="${DQIX_BATTLE_TRIAL:-$fixtures/battle-2}"
export DQIX_STORY_TRIAL="${DQIX_STORY_TRIAL:-$fixtures/story}"
export DQIX_JOINED_TRIAL="${DQIX_JOINED_TRIAL:-$fixtures/joined}"
export DQIX_REVIEW_TRIAL="${DQIX_REVIEW_TRIAL:-$fixtures/joined-review-3}"
export DQIX_GROTTO="${DQIX_GROTTO:-$fixtures/grotto}"
bun run --cwd world rules
bun server/test/baseline.ts
report=$(mktemp)
trap 'rm -f "$report"' EXIT
bun run check --reporter=junit --reporter-outfile="$report"
if ! grep -q '^<testsuites .* skipped="0"' "$report"; then
  echo "Deploy check requires zero skipped tests. Check private fixtures and the debug build." >&2
  exit 1
fi
