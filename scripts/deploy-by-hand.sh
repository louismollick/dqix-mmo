#!/bin/bash
# What .github/workflows/deploy.yml does, from the owner's Mac, for when
# GitHub Actions can't run it (its minutes ran out: `gh workflow list --all`
# shows deploy disabled). Deploys origin/main, checked out and clean:
#
#   git switch --detach origin/main && scripts/deploy-by-hand.sh
#
# Needs `bunx wrangler login`, `gh` signed in, Docker, `ssh vps` (the shadow's
# server, as ubuntu) and scripts/setup-toolchain.sh's tools. Like deploy.yml:
# the site is built, the shadow's image starts in a slot of its own (built
# here for the server's arm64 and loaded over SSH, so no registry), the
# Worker goes out pointed at that slot once it runs the site's engine and
# answers, then the older slots drain.
# shellcheck disable=SC2029 # (the ssh commands are expanded here, on purpose)
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
SHADOW=louismollick-server/scripts/deploy-dqix-shadow.sh # on the server, from its home
IMAGE=ghcr.io/louismollick/dqix-mmo-shadow:latest           # the name that script starts

git fetch -q origin main
if [ "$(git rev-parse HEAD)" != "$(git rev-parse origin/main)" ] || [ -n "$(git status --porcelain)" ]; then
  echo "check out origin/main, clean: git switch --detach origin/main" >&2
  exit 1
fi

bun install --frozen-lockfile
scripts/setup-toolchain.sh
scripts/check-reproducible-runtime.sh
# the site's settings deploy.yml gives its build (repo variables)
VITE_CLERK_PUBLISHABLE_KEY=$(gh variable get VITE_CLERK_PUBLISHABLE_KEY)
VITE_POSTHOG_KEY=$(gh variable get VITE_POSTHOG_KEY)
export VITE_CLERK_PUBLISHABLE_KEY VITE_POSTHOG_KEY
scripts/deploy.sh build

docker build --platform linux/arm64 -f apps/shadow/Dockerfile -t "$IMAGE" .
docker save "$IMAGE" | gzip | ssh vps 'gunzip | docker load'
# (</dev/null: no token, so the server starts the image just loaded instead of pulling one)
read -r slot running <<<"$(ssh -o ServerAliveInterval=30 vps "$SHADOW start" </dev/null)"
want=$(bun -e 'import { engineVersion } from "./apps/shadow/src/engine-version"; console.log(engineVersion("engine"))')
echo "shadow $slot: engine $running, site: engine $want"
[ "$running" = "$want" ]
[ "$(curl -s --max-time 20 "https://dqix-shadow.louismollick.com/$slot/session")" = "bad ticket" ]

bun run --filter @dqix-mmo/server deploy:visits
bun run --filter @dqix-mmo/server deploy --var "SHADOW_SLOT:$slot"
ssh vps "$SHADOW commit $slot" </dev/null
echo "deployed $(git rev-parse --short HEAD), shadow $slot"
