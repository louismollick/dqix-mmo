#!/bin/bash
# [--local|--large] solo|crowd|split|party|field PLAYERS DURATION [--ticks] [--mixed] [--plain]
# solo and split support up to 100. split needs t0.sav and 0.sav on different,
# encounter-free maps. One map supports 64 players (63 remote actors).
# --ticks interprets the duration as exact ticks per player (7200 includes two
# periodic checkpoints). --local is an uncapped smoke test, not a capacity run.
# --large keeps one CPU but gives the container 6 GiB including temporary files.
set -euo pipefail
umask 077
cd "$(git rev-parse --show-toplevel)"
: "${DQIX_ROM:?Set DQIX_ROM}" "${DQIX_PARTY_SAVES:?Set DQIX_PARTY_SAVES}"
local_run=false
memory=2650
case ${1:-} in
  --local) local_run=true; shift ;;
  --large) memory=6144; shift ;;
esac
stage=$(mktemp -d "${TMPDIR:-/tmp}/dqix-load.XXXXXXXX")
trap 'rm -rf "$stage"' EXIT
stage=$(cd "$stage" && pwd -P)
if [[ ! -O "$stage" ]] || git -C "$stage" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo 'Use a private temporary directory outside the checkout' >&2
  exit 1
fi
mkdir -p "$stage"/{fixtures,server,game/build,node_modules/@dqix,packages,e2e,tmp}
cp "$DQIX_ROM" "$stage/fixtures/game.nds"
case ${1:-} in
  party|field) cp "$DQIX_PARTY_SAVES"/{f0,f1,f2,f3}.sav "$stage/fixtures/" ;;
  split) cp "$DQIX_PARTY_SAVES"/{t0,0}.sav "$stage/fixtures/" ;;
  *) cp "$DQIX_PARTY_SAVES/t0.sav" "$stage/fixtures/" ;;
esac
cp -R server/src "$stage/server"
# Fail closed on server changes. Never edit the real admission limit, game
# clock or scheduler. Only fix the simulated RTC, not session/timeout clocks.
patch_copy() {
  local file="$stage/server/src/$1.ts" anchor=$2 replacement=$3
  awk -v anchor="$anchor" -v replacement="$replacement" '
    (pos = index($0, anchor)) {
      $0 = substr($0, 1, pos - 1) replacement substr($0, pos + length(anchor))
      matches++
    }
    {print}
    END {if (matches != 1) exit 1}
  ' "$file" > "$file.tmp" || {
    echo "Update benchmark instrumentation for $1.ts ($anchor)" >&2
    exit 1
  }
  mv "$file.tmp" "$file"
}
patch_copy online 'limit > 8)' 'limit > 100)'
patch_copy main '      advance();' '      probe.tick(sockets, advance);'
patch_copy main 'if (socket.send(packet, true)' 'probe.picture(ghosts); if (socket.send(packet, true)'
patch_copy main 'else data.listen = true;' 'else { probe.backpressure++; data.listen = true; }'
patch_copy main 'missingArt++;' 'missingArt++; probe.missingArt++;'
patch_copy game 'Number.parseInt(hero.slice(0, 6), 16) || 0' 'probe.phase(hero)'
patch_copy game 'bootTime: Math.floor(Date.now() / 1000)' 'bootTime: 1760000000'
patch_copy game 'throw new Error("stale checkpoint");' 'throw new Error("stale checkpoint"); probe.checkpoints++;'
patch_copy ghost 'drawing: reproject(target.words, model.drawing)' 'drawing: (probe.projections++, reproject(target.words, model.drawing))'
for name in main game ghost; do
  echo 'import { probe } from "../../e2e/load-probe.ts";' >> "$stage/server/src/$name.ts"
done
cp game/build/game.{json,wasm} "$stage/game/build"
cp e2e/{load,load-probe}.ts "$stage/e2e/"
for package in rom sound wire; do
  mkdir -p "$stage/packages/$package"
  cp -R "packages/$package/src" "packages/$package/package.json" "$stage/packages/$package"
  ln -s "../../packages/$package" "$stage/node_modules/@dqix/$package"
done
for package in openid-client jose oauth4webapi; do
  cp -RL node_modules/.bun/"$package"@*/node_modules/"$package" "$stage/node_modules/"
done
if $local_run; then
  cd "$stage"
  env -i PATH="$PATH" DQIX_LOAD_LOCAL=1 TMPDIR="$stage/tmp" DQIX_ROM="$stage/fixtures/game.nds" \
    DQIX_PARTY_SAVES="$stage/fixtures" bun e2e/load.ts "$@"
  exit
fi
# A hundred distinct snapshots plus saves, WAL and checkpoint writes can fill 256 MiB.
docker run --rm --cpus=1 --memory="${memory}m" --memory-swap="${memory}m" --network=none --read-only \
  --tmpfs /tmp:rw,noexec,nosuid,size=512m --cap-drop=ALL --security-opt=no-new-privileges \
  --pids-limit=100 --user "$(id -u):$(id -g)" -v "$stage:/app:ro" -w /app \
  -e DQIX_LOAD_MIB="$memory" -e DQIX_ROM=/app/fixtures/game.nds -e DQIX_PARTY_SAVES=/app/fixtures \
  oven/bun:1.4.5-slim bun e2e/load.ts "$@"
