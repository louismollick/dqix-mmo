#!/bin/bash
# Check private library saves against same-frame original RAM in fresh cartridge boots.
# Negative control with two saves on the same map. In a fresh scratch directory
# outside Git, copy 0018638.sav as both 0018548.sav and 0018638.sav. Running
# this script with CAPTURES SCRATCH 18548 18638 must fail position, pass, exit 1.
set -euo pipefail
if [[ $# -lt 3 ]]; then
  echo "Usage: $0 CAPTURES LIBRARY FRAME [FRAME ...]" >&2
  exit 1
fi
: "${DQIX_ROM:?}" "${DESMUME_SOURCE:?Set to the 0.9.11 source tar.gz}"
root=$(cd "$(dirname "$0")/reference" && pwd -P)
captures=$(cd "$1" && pwd -P)
library=$(cd "$2" && pwd -P)
shift 2
for frame in "$@"; do
  if [[ ! $frame =~ ^[0-9]{1,7}$ ]]; then
    echo "Expected a frame number, got $frame" >&2
    exit 1
  fi
  name=$(printf '%07d' "$((10#$frame))")
  if [[ ! -s "$captures/$name.ram.gz" || ! -s "$library/$name.sav" ]]; then
    echo "Missing capture or save for frame $frame" >&2
    exit 1
  fi
done

docker run --rm --pull=never --network none --cap-drop ALL --security-opt=no-new-privileges \
  --user "$(id -u):$(id -g)" --read-only --tmpfs /tmp:exec,size=1g -e HOME=/tmp -e TZ=UTC \
  -v "$root:/reference:ro" -v "$DESMUME_SOURCE:/source.tar.gz:ro" -v "$DQIX_ROM:/rom.nds:ro" \
  -v "$captures:/captures:ro" -v "$library:/library:ro" -w /tmp node:24 \
  bash -euc '
    echo "3ab34ba6cc009566245025c1dd94bf449b6a1b416d24387cb42e183c78e38896  /source.tar.gz" | sha256sum -c
    echo "c7c3014c237900c8281289b8bc76a781969b6278  /rom.nds" | sha1sum -c
    tar xzf /source.tar.gz --strip-components=1 desmume-0.9.11/src
    sed -i "s/\"__VA_ARGS__/\" __VA_ARGS__/g" src/wifi.cpp
    mkdir build
    make -s -j4 -C build -f /reference/Makefile
    build/runner >/dev/null
    node /reference/check.ts "$@"
  ' reference "$@"
