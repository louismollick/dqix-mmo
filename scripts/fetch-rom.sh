#!/bin/bash
# CI only (.github/workflows/ci.yml): the ROM and the base save into rom/ (as
# AGENTS.md "The ROM and saves"), from the private R2 bucket dqix-mmo-rom.
# Needs CLOUDFLARE_API_TOKEN and CLOUDFLARE_ACCOUNT_ID. Locally, rom/ is yours.
# Run before `bun install`, with wrangler from npm, run outside the checkout:
# a dependency a branch adds then never runs while the token is around.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$ROOT/rom"
cd "$(mktemp -d)"
for f in dqix.nds base.sav; do
  WRANGLER_SEND_METRICS=false bunx wrangler@4.169.0 r2 object get "dqix-mmo-rom/$f" --remote --file "$ROOT/rom/$f" >/dev/null
done
ls -l "$ROOT/rom"
