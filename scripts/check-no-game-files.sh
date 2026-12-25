#!/bin/bash
# No argument checks the index. <base> checks each commit since that base.
# --all checks all of HEAD's history, including files deleted again in later commits.
set -euo pipefail
changes() {
  local flags=(--raw -z --no-abbrev --no-renames --diff-filter=AMT)
  if [ "$#" -eq 0 ]; then
    git diff --cached "${flags[@]}" --
  else
    if [ "$(git rev-parse --is-shallow-repository)" != false ]; then
      echo "Need full history to check game files" >&2
      return 1
    fi
    local range=HEAD
    # Unknown base (including a new branch's zero SHA) means all history.
    if [ "$1" != --all ] && git cat-file -e "$1^{commit}" 2>/dev/null; then range="$1..HEAD"; fi
    git log --format= --root --diff-merges=first-parent "${flags[@]}" "$range" --
  fi
}
changes "$@" | python3 "$(dirname "$0")/check-game-blobs.py"
