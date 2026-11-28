#!/bin/bash
# Installs what scripts/build-engine-web.sh needs into .tools/ (gitignored),
# nothing system-wide: Python 3.12 with PyYAML (the recompiler) and emsdk
# (Emscripten, the C -> WebAssembly compiler). Needs uv and git.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T="$ROOT/.tools"
EMSDK_VERSION=7.0.1
mkdir -p "$T"

if [ ! -x "$T/venv/bin/python" ]; then
  UV_PYTHON_INSTALL_DIR="$T/python" uv venv --python 3.12 "$T/venv"
  uv pip install --python "$T/venv/bin/python" pyyaml
fi

if [ ! -d "$T/emsdk" ]; then
  git clone --depth 1 https://github.com/emscripten-core/emsdk.git "$T/emsdk"
fi
cd "$T/emsdk"
EMSDK_PYTHON="$T/venv/bin/python" ./emsdk install "$EMSDK_VERSION"
EMSDK_PYTHON="$T/venv/bin/python" ./emsdk activate "$EMSDK_VERSION"
echo "Toolchain ready in $T"
