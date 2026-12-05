# Sourced (not run) by build-engine-web.sh and build-toolchain-bundle.sh:
# puts emsdk from .tools/ on PATH and defines how the browser engine is
# compiled and linked. The toolchain bundle is what players' browsers link the
# game against, so both scripts must agree: the flags live only here.
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
T="$ROOT/.tools"
PY="$T/venv/bin/python"
export EMSDK_PYTHON="$PY" EMSDK_QUIET=1
# emsdk_env.sh unsets EM_CACHE; keep one set by the caller (e.g. a writable copy)
_em_cache=${EM_CACHE:-}
# shellcheck disable=SC1091
source "$T/emsdk/emsdk_env.sh"
[ -n "$_em_cache" ] && export EM_CACHE="$_em_cache"
NPROC=${NPROC:-$(sysctl -n hw.ncpu 2>/dev/null || nproc)}   # NPROC=6: fewer parallel jobs
# The runtime is compiled the same on every build: upstream's report.c stamps
# __DATE__/__TIME__, and a new stamp is a new toolchain version, which makes
# every player build the game again (scripts/check-reproducible-runtime.sh).
export SOURCE_DATE_EPOCH=0

# Recompiler flags besides --extract/--out (the bundle passes them to the browser in recomp/args.json)
RECOMP_ARM9_ARGS=(--config config/usa/arm9 --hle hle.txt --interpret interpret.txt --patch patches.txt --tags tags.txt --wrap wrap.txt)
RECOMP_ARM7_ARGS=(--hle hle7.txt)

# Generated C: build.mk compiles it with $(CFLAGS) $(PORTABLE). The browser
# runs the same compile, as the clang -cc1 line emcc makes from these.
WEB_CFLAGS="-O1 -w"
WEB_PORTABLE="-fsigned-char -ffp-contract=off"
# PORTABLE: build.mk's macOS defines hide strcasecmp/select in Emscripten's libc.
# NET_LIBS/SYS_LIBS: no host libraries in the browser.
WEB_MAKE=(CC=emcc FRONTEND=none WEB_GL=1 TLS=0 OBJ=build/obj-web CFLAGS="$WEB_CFLAGS" PORTABLE="$WEB_PORTABLE" NET_LIBS= SYS_LIBS=)
# Link: -O1 runs wasm-ld only (no wasm-opt), which is all the browser's LLD does.
WEB_LDFLAGS="-O1 -sJSPI -sJSPI_EXPORTS=main,coro_jspi_entry -sMODULARIZE -sEXPORT_ES6 -sENVIRONMENT=web,worker \
  -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=4MB -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sINVOKE_RUN=0 -sEXIT_RUNTIME=0 -sFORCE_FILESYSTEM \
  -sEXPORTED_FUNCTIONS=_main,_coro_jspi_entry,_dqix_screen,_dqix_frame,_dqix_keys,_dqix_audio,_dqix_audio_frames,_dqix_set_touch,_dqix_ram,_dqix_canvass_card,_dqix_canvass_inject,_dqix_in_questers_rest,_dqix_player_id,_dqix_hero,_dqix_ghosts,_dqix_air_layout,_dqix_visit_leave,_dqix_bootskip,_dqix_gl_layout,_dqix_set_pointer,_dqix_set_enhanced,_dqix_gl_enhanced,_malloc,_free \
  -sEXPORTED_RUNTIME_METHODS=FS,ENV,HEAPU8,HEAPU16,HEAPU32,callMain,specialHTMLTargets"
