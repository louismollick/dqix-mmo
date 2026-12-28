#!/bin/sh
set -eu
[ "$#" -eq 0 ] || { echo "Deploy checks require all private comparisons" >&2; exit 1; }
[ -z "${DQIX_BUILD+x}" ] || { echo "Unset DQIX_BUILD to test the release build" >&2; exit 1; }
proof=game/build/checked-release
rm -f "$proof"
before=$(sh scripts/release-version.sh --tree)
bun game/tools/build.ts --debug
bun run --cwd world rules
version=$(sh scripts/release-version.sh --rules)
if [ "$before" != "$(git rev-parse HEAD^{tree})" ]; then
  echo "Sources changed while building" >&2
  exit 1
fi
bun server/test/inputs.ts
bun server/test/baseline.ts
bun server/test/deploy-check.ts
if [ "$version" != "$(sh scripts/release-version.sh --rules)" ]; then
  echo "Sources or builds changed during deploy checks" >&2
  exit 1
fi
printf '%s\n' "$version" > "$proof"
