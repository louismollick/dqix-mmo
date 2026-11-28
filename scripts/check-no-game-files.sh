#!/bin/bash
# Refuses ROMs, saves and anything built from the ROM (generated C, wasm,
# extracted binaries, frame dumps: they are under known paths, or large).
# Checks the blobs git would store, not the working tree.
#
#   scripts/check-no-game-files.sh           # what is staged (.githooks/pre-commit)
#   scripts/check-no-game-files.sh <commit>  # what changed from <commit> to HEAD (CI)
set -euo pipefail
LIMIT=2000000
if [ $# -eq 0 ]; then
  range=(--cached)
else
  base=$1
  # A new branch (all zeros) or an unknown commit: check everything against the empty tree.
  git cat-file -e "$base^{commit}" 2>/dev/null || base=$(git hash-object -t tree /dev/null)
  range=("$base" HEAD)
fi

bad=0
# --raw -z: ":<old mode> <new mode> <old blob> <new blob> <status>" NUL path NUL
while IFS= read -r -d '' meta && IFS= read -r -d '' path; do
  blob=$(echo "$meta" | cut -d' ' -f4)
  lower=$(echo "$path" | tr '[:upper:]' '[:lower:]')
  case "$lower" in
    *.nds | *.sav | *.zip | *.ppm | *.bmp | *.wasm | *.o | *.a | \
      rom/* | local/* | build/* | engine/build/* | engine/game/* | engine/gen/* | engine/gen7/* | engine/extract/*)
      echo "refusing a ROM, save or generated file: $path"
      bad=1
      continue
      ;;
  esac
  size=$(git cat-file -s "$blob")
  if [ "$size" -gt $LIMIT ]; then
    echo "refusing a large file (${size} bytes, maybe ROM-derived): $path"
    bad=1
  fi
done < <(git diff "${range[@]}" --raw -z --no-abbrev --no-renames --diff-filter=AM)
exit $bad
