/* The browser build's window on the game: addresses the page reads and
 * writes directly in wasm memory. Each frame the page draws g_screen to a
 * canvas and writes the pressed buttons into g_fe_keys, which input_update()
 * merges. */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <stdint.h>
#include "nds.h"
#include "frontend.h"

EMSCRIPTEN_KEEPALIVE uint32_t* dqix_screen(void) { return &g_screen[0][0]; }
EMSCRIPTEN_KEEPALIVE uint64_t* dqix_frame(void) { return &g_frame; }
EMSCRIPTEN_KEEPALIVE uint16_t* dqix_keys(void) { return &g_fe_keys; }
/* The DS's 4 MB main RAM (0x02000000-0x023FFFFF): the MMO layer reads the
 * Hero from it and writes received guest cards into it. */
EMSCRIPTEN_KEEPALIVE uint8_t* dqix_ram(void) { return g_main_ram; }
/* The mouse on the bottom screen, in its pixels (0-255, 0-191). */
EMSCRIPTEN_KEEPALIVE void dqix_set_touch(int down, int x, int y) { g_fe_touch = down; g_fe_tx = x; g_fe_ty = y; }

/* The game runs on the page's main thread (JSPI), so once per frame it
 * suspends here and lets the browser draw and handle input (Module.webFrame:
 * present g_screen, then wait for the next animation frame). No-op when the
 * page sets none. */
EM_ASYNC_JS(void, web_frame_hook, (void), {
    if (Module.webFrame) await Module.webFrame();
});
#endif
