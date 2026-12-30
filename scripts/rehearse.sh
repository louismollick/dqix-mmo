#!/bin/sh
# Run from a staged release on the Docker host. No public port or network,
# no persistent data, and no deployment to the active service.
set -eu
: "${DQIX_ROM:?Set DQIX_ROM to an absolute path on this host}"
cd "$(dirname "$0")"
test -f "$DQIX_ROM"
if [ -f world/build/rules.wasm ]; then
  set -- bun /app/server/tools/rehearse-rooms.ts
else
  test -f game/build/game.wasm
  set -- sh -es
fi
exec docker run --rm --init --network none --read-only --cap-drop ALL \
  --user "$(id -u):$(id -g)" --security-opt no-new-privileges \
  --cpus 1 --memory 2400m --memory-swap 2400m --pids-limit 100 \
  --tmpfs /tmp:rw,noexec,nosuid,size=192m \
  --mount "type=bind,src=$PWD,dst=/app,readonly" \
  --mount "type=bind,src=$DQIX_ROM,dst=/private/game.nds,readonly" \
  -e DQIX_ROM=/private/game.nds -e DQIX_SITE=/app/client/dist \
  -e DQIX_DB=/tmp/play.sqlite -e DQIX_SEATS=4 -e DQIX_METRICS=1 \
  -i -w /tmp oven/bun:1.4.5-slim "$@" <<'PROBE'
start() {
  bun /app/server/src/main.ts &
  pid=$!
  trap 'kill "$pid" 2>/dev/null || true' EXIT
  bun -e 'for(let i=0;i<200;i++){
    const ok=await fetch("http://127.0.0.1:8080/healthz").then(r=>r.status===204,()=>false);
    if (ok) process.exit(0);
    await Bun.sleep(100);
  }
  throw new Error("Health check failed")'
}
stop() {
  kill "$pid"
  wait "$pid"
  trap - EXIT
}
code=$(bun /app/server/src/provision.ts)
start
session=$(CODE="$code" bun -e '
  const origin="http://127.0.0.1:8080";
  const r=await fetch(origin+"/api/session",{method:"POST",headers:{origin},body:process.env.CODE});
  if (r.status!==204) throw new Error("Provisioning failed");
  console.log(r.headers.get("set-cookie").split(";")[0]);')
bun /app/server/tools/backup.ts "$DQIX_DB" /tmp/backup
stop
bun /app/server/tools/backup.ts /tmp/backup/preview.sqlite /tmp/restore
export DQIX_DB=/tmp/restore/preview.sqlite
start
SESSION="$session" bun -e '
  const r=await fetch("http://127.0.0.1:8080/api/heroes",{headers:{cookie:process.env.SESSION}});
  if (!r.ok || !Array.isArray(await r.json())) throw new Error("Session lost after restore");'
stop
echo "Restored session verified after restart"
PROBE
