#!/bin/sh
set -eu

bun server/test/baseline.ts
report=$(mktemp)
trap 'rm -f "$report"' EXIT
bun run check --reporter=junit --reporter-outfile="$report"
if ! grep -q '^<testsuites .* skipped="0"' "$report"; then
  echo "Deploy check requires zero skipped tests. Check private fixtures and the debug build." >&2
  exit 1
fi
