#!/bin/bash
# Replay the original cartridge offline. Output contains private game data.
set -euo pipefail
umask 077
: "${DQIX_ROM:?}" "${DQIX_MOVIE_INPUT:?}" "${DESMUME_SOURCE:?Set to the 0.9.11 source tar.gz}"
if [[ $# -lt 1 || $# -gt 3 || ! ${2:-1313897} =~ ^[1-9][0-9]{0,6}$ ]]; then
  echo "Usage: $0 NEW_DIRECTORY [LAST_FRAME [RESUME.dst]]" >&2
  exit 1
fi
root=$(cd "$(dirname "$0")/reference" && pwd -P)
parent=$(cd "$(dirname "$1")" && pwd -P)
if git -C "$parent" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo "Store reference data outside Git" >&2
  exit 1
fi
out="$parent/$(basename "$1")"
mkdir -m 700 "$out"
args=("${2:-1313897}")
resume=()
if [[ $# == 3 ]]; then
  resume=(-v "$3:/resume.dst:ro")
  args+=(/resume.dst)
fi
docker run --rm --network none --cap-drop ALL --security-opt=no-new-privileges \
  --user "$(id -u):$(id -g)" --read-only --tmpfs /tmp:exec,size=1g -e HOME=/tmp -e TZ=UTC \
  -v "$root:/reference:ro" -v "$DESMUME_SOURCE:/source.tar.gz:ro" -v "$DQIX_ROM:/rom.nds:ro" \
  -v "$DQIX_MOVIE_INPUT:/usa.dsm:ro" -v "$out:/out" ${resume[@]+"${resume[@]}"} -w /tmp node:24 \
  bash -euc '
    sha256sum -c <<CHECK
3ab34ba6cc009566245025c1dd94bf449b6a1b416d24387cb42e183c78e38896  /source.tar.gz
43ead6237af124655ba16bfc10a0bf19b3d35f735f6a58fb2e5e79a71bf8a4a7  /usa.dsm
CHECK
    echo "c7c3014c237900c8281289b8bc76a781969b6278  /rom.nds" | sha1sum -c
    tar xzf /source.tar.gz --strip-components=1 desmume-0.9.11/src
    # C++11 treats the adjacent macro name as a literal suffix.
    sed -i "s/\"__VA_ARGS__/\" __VA_ARGS__/g" src/wifi.cpp
    mkdir build
    make -s -j4 -C build -f /reference/Makefile
    build/runner
    test -s .config/desmume/rom.dsv
    build/runner "$@"
  ' reference "${args[@]}"
