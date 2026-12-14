#!/bin/bash
# CI only (.github/workflows/ci.yml): the ROM and the base save into rom/ (as
# AGENTS.md "The ROM and saves"), from the private R2 bucket dqix-mmo-rom.
# Needs CLOUDFLARE_API_TOKEN and CLOUDFLARE_ACCOUNT_ID. Locally, rom/ is yours.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$ROOT/rom"
cd "$ROOT/apps/server"
for f in dqix.nds base.sav; do
  WRANGLER_SEND_METRICS=false bunx wrangler r2 object get "dqix-mmo-rom/$f" --remote --file "$ROOT/rom/$f" >/dev/null
done
ls -l "$ROOT/rom"
