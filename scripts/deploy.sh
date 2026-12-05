#!/bin/bash
# `bun run deploy`: builds the toolchain bundle and uploads it to R2 (once per
# version), then builds the site (which names that version) and deploys the
# Worker. Needs scripts/setup-toolchain.sh once, and `bunx wrangler login`.
# `scripts/deploy.sh build` stops before the Worker (.github/workflows/deploy.yml
# updates the shadow in between). A deploy to a server whose shadow runs in
# slots (README "Hosting the shadow") needs SHADOW_SLOT=sN, the slot that runs
# this engine; without slots, SHADOW_SLOT= (empty).
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUCKET=dqix-mmo-toolchain # r2_buckets in apps/server/wrangler.jsonc

"$ROOT/scripts/build-toolchain-bundle.sh"
V=$(cat "$ROOT/build/toolchain/version")

cd "$ROOT/apps/server"
wrangler() { bunx wrangler "$@"; }
wrangler r2 bucket info "$BUCKET" >/dev/null 2>&1 || wrangler r2 bucket create "$BUCKET"
# sdk.zip goes up last, so its presence means the whole version is there
if wrangler r2 object get "$BUCKET/$V/sdk.zip" --remote --pipe >/dev/null 2>&1; then
  echo "== Toolchain $V is already uploaded"
else
  echo "== Uploading toolchain $V"
  (cd "$ROOT/build/toolchain/$V" && find . -type f ! -name sdk.zip | sed 's|^\./||'; echo sdk.zip) |
    while read -r f; do
      # <file>.br (build-toolchain-bundle.sh) is stored as <file>, brotli'd
      put=(r2 object put "$BUCKET/$V/${f%.br}" --remote --file "$ROOT/build/toolchain/$V/$f")
      [[ $f == *.br ]] && put+=(--content-encoding br)
      wrangler "${put[@]}" </dev/null
    done
fi

cd "$ROOT"
bun run --filter @dqix-mmo/web build
[ "${1:-}" = build ] && exit 0
if [ -z "${SHADOW_SLOT+set}" ]; then
  echo "SHADOW_SLOT: the shadow slot that runs this engine (empty for a shadow without slots)" >&2
  exit 1
fi
# the Visit rooms' Worker first: the main one binds its class
bun run --filter @dqix-mmo/server deploy:visits
bun run --filter @dqix-mmo/server deploy ${SHADOW_SLOT:+--var "SHADOW_SLOT:$SHADOW_SLOT"}
