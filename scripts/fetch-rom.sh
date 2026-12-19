#!/bin/bash
# CI only (.github/workflows/ci.yml): the ROM, the base save and the Japanese
# language file into rom/ (as AGENTS.md "The ROM and saves"), from the private
# R2 bucket dqix-mmo-rom. The language file is made from the USA and Japan ROMs
# (docs/language-files.md); after a change to engine/tools/lang_*.py, make it
# again and upload it:
#   bunx wrangler r2 object put dqix-mmo-rom/ja-language.txt --remote --file rom/ja-language.txt
# Needs CLOUDFLARE_API_TOKEN and CLOUDFLARE_ACCOUNT_ID. Locally, rom/ is yours.
# Run before `bun install`, with wrangler from npm, run outside the checkout:
# a dependency a branch adds then never runs while the token is around.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$ROOT/rom"
cd "$(mktemp -d)"
for f in dqix.nds base.sav ja-language.txt; do
  WRANGLER_SEND_METRICS=false bunx wrangler@4.169.0 r2 object get "dqix-mmo-rom/$f" --remote --file "$ROOT/rom/$f" >/dev/null
done
ls -l "$ROOT/rom"
