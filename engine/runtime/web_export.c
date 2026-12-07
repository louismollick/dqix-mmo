/* The browser build's window on the game: addresses the page reads and
 * writes directly in wasm memory. Each frame the page draws g_screen to a
 * canvas and writes the pressed buttons into g_fe_keys, which input_update()
 * merges. */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <stddef.h>
#include <stdint.h>
#include "nds.h"
#include "journal.h"
#include "frontend.h"
#include "canvass.h"
#include "ghost.h"
#include "visit_bot.h"
#include "bootskip.h"
#include "autosave.h"
#include "upstream_globals.h"
#include "name_keys.h"

EMSCRIPTEN_KEEPALIVE uint32_t* dqix_screen(void) { return &g_screen[0][0]; }
EMSCRIPTEN_KEEPALIVE uint64_t* dqix_frame(void) { return &g_frame; }
EMSCRIPTEN_KEEPALIVE uint16_t* dqix_keys(void) { return &g_fe_keys; }
/* This frame's sound (frontend_none.c): stereo int16 samples, and how many frames of them. */
EMSCRIPTEN_KEEPALIVE int16_t* dqix_audio(void) { return g_web_audio; }
EMSCRIPTEN_KEEPALIVE uint32_t dqix_audio_frames(void) { return g_web_audio_frames; }
/* The DS's 4 MB main RAM (0x02000000-0x023FFFFF): the MMO layer reads the
 * Hero from it. */
EMSCRIPTEN_KEEPALIVE uint8_t* dqix_ram(void) { return g_main_ram; }
/* Canvassing (canvass.h). Cards are 232 bytes the page copies in and out of
 * wasm memory (malloc'd). The ID is 48 bits, exact in a JS number. */
EMSCRIPTEN_KEEPALIVE int dqix_canvass_card(uint8_t* out, int map) { return canvass_card(out, map); }
EMSCRIPTEN_KEEPALIVE int dqix_canvass_inject(const uint8_t* card) { return canvass_inject(card); }
EMSCRIPTEN_KEEPALIVE int dqix_in_questers_rest(void) { return canvass_in_rest(); }
EMSCRIPTEN_KEEPALIVE double dqix_player_id(void) { return (double)canvass_player_id(); }
/* Ghosts (ghost.h): the Hero's state, or 0 when there is none, valid until
 * the next call; and the Ghost table the page fills each frame. */
EMSCRIPTEN_KEEPALIVE GhostHero* dqix_hero(void) { static GhostHero h; return ghost_read_hero(&h) ? &h : 0; }
EMSCRIPTEN_KEEPALIVE Ghost* dqix_ghosts(void) { return g_ghosts; }
/* The byte offsets of ghost.h's structs, for the page (apps/web/src/game/structs.ts reads them in this order). */
EMSCRIPTEN_KEEPALIVE const uint32_t* dqix_structs(void) {
    static const uint32_t s[] = {
        offsetof(GhostHero, free), offsetof(GhostHero, pose), offsetof(GhostHero, look), offsetof(GhostHero, name),
        GHOST_NAME_SIZE, offsetof(GhostHero, vocation), offsetof(GhostHero, level),
        offsetof(GhostPose, x), offsetof(GhostPose, y), offsetof(GhostPose, z), offsetof(GhostPose, facing),
        offsetof(GhostPose, pkg), offsetof(GhostPose, anim), offsetof(GhostPose, time), offsetof(GhostPose, step),
        sizeof(Ghost), offsetof(Ghost, on), offsetof(Ghost, pose), offsetof(Ghost, plate_on), offsetof(Ghost, plate_x),
        offsetof(Ghost, plate_y), offsetof(Ghost, own), offsetof(Ghost, look),
        GHOST_MAX, GHOST_LOOK_SIZE,
    };
    return s;
}
/* Where the Hero is drawn (ghost.h g_hero_box): on, x, head y, feet y. */
EMSCRIPTEN_KEEPALIVE int32_t* dqix_hero_box(void) { return g_hero_box; }
/* A Visit: this player ends it, or (alone) leaves it while the others play on
 * (visit_bot.h); the party's end wins over leaving alone. */
EMSCRIPTEN_KEEPALIVE void dqix_visit_leave(int alone) { if (!alone || !g_visit_leave) g_visit_leave = alone ? 2 : 1; }
/* Auto-save (autosave.h): a quick save as soon as the player is free to walk; how many were
 * written, and how many asked for couldn't be made. */
EMSCRIPTEN_KEEPALIVE void dqix_quick_save(void) { autosave_request(); }
EMSCRIPTEN_KEEPALIVE uint32_t dqix_quick_saves(void) { return autosave_count(); }
EMSCRIPTEN_KEEPALIVE uint32_t dqix_quick_saves_failed(void) { return autosave_failed(); }
/* A Visit: this player asked to end it, or learned another did: their console goes back to the
 * Quester's Rest 1F once they are free to walk (visit_bot.h). */
EMSCRIPTEN_KEEPALIVE void dqix_visit_go_home(void) { g_visit_go_home = 1; }
/* A Hero's save (64 KB) put in the running game, as if on the card at power-on: before START
 * is pressed on the title screen (card.c backup_insert); 0 once too late. */
EMSCRIPTEN_KEEPALIVE int dqix_set_save(const uint8_t* img, uint32_t size) { return backup_insert(img, size); }
/* Boot skip (bootskip.h, DQIX_BOOTSKIP=1): 1 while the page should run frames unseen and unpaced. */
EMSCRIPTEN_KEEPALIVE int dqix_bootskip(void) { return bootskip_active(); }
/* A skipped scene (journal.h g_unseen): draw one frame in `every` (0: back to normal). */
EMSCRIPTEN_KEEPALIVE void dqix_set_unseen(int every) { g_unseen = every > 0 ? every : 0; }
/* Frame skip: the next frame's 2D and picture aren't made (the page is behind the DS's pace; called from
 * its frame hook), its 3D still is (the game may swap a new one only every other frame). Not while a name's
 * keyboard shows: name_keys.c reads it from the picture every frame. 1 if the frame is skipped. */
EMSCRIPTEN_KEEPALIVE int dqix_skip_next(void) {
    if (g_name_keys) return 0;
    g_skip_frame = g_frame + 1;
    return 1;
}
/* The journal (journal.c, with DQIX_JOURNAL=1): what was recorded since the
 * last take, for the server's shadow; its bytes are at dqix_journal_taken(). */
EMSCRIPTEN_KEEPALIVE uint32_t dqix_journal_take(void) { return journal_take(); }
EMSCRIPTEN_KEEPALIVE const uint8_t* dqix_journal_taken(void) { return journal_taken(); }
/* The mouse on the bottom screen, in its pixels (0-255, 0-191). */
EMSCRIPTEN_KEEPALIVE void dqix_set_touch(int down, int x, int y) { g_fe_touch = down; g_fe_tx = x; g_fe_ty = y; }
/* A character typed on the PC's keyboard while a new character's name's keyboard shows (dqix_hud
 * flag 64): a Unicode code point, 8 the arrow back, 10 OK (name_keys.c presses the game's keys). */
EMSCRIPTEN_KEEPALIVE void dqix_type(unsigned c) { name_keys_type(c); }
/* A controller's sticks (-32767..32767, y down), like frontend_sdl.c's
 * pad_bits: the left one walks in any direction while the Hero is free to
 * walk and is the D-pad everywhere else (input.c); the right one turns the
 * camera. Exported by EMSCRIPTEN_KEEPALIVE alone (not in web-env.sh's list). */
EMSCRIPTEN_KEEPALIVE void dqix_set_sticks(int lx, int ly, int rx) {
    uint16_t s = 0;
    if (lx > 16000) s |= 1 << 4; if (lx < -16000) s |= 1 << 5;
    if (ly < -16000) s |= 1 << 6; if (ly > 16000) s |= 1 << 7;
    g_fe_stick_x = lx; g_fe_stick_y = ly; g_fe_stick_keys = s; g_fe_rstick_x = rx;
    g_analog_walk = 1;                                       /* the browser always walks in any direction */
}

/* The Visit bot's progress (visit_bot.c), only when it changes: the page's
 * loading screen (apps/web/src/visit/console-worker.ts). Here, not in
 * visit_bot.c: emcc finds EM_JS only in this plain object (see
 * scripts/build-toolchain-bundle.sh). */
EM_JS(void, bot_news, (int phase, int party, int tries, int frame), {
    if (Module.onVisitBot) Module.onVisitBot(phase, party, tries, frame);
});

/* WebGL2 has no glEnablei/glDisablei/glColorMaski (GLES 3.2): gl_render.c
 * calls these, through OES_draw_buffers_indexed (web_gl.c makes Enhanced
 * need it). */
EM_JS(void, web_glEnablei, (unsigned cap, unsigned i), {
    (GLctx.dbi || (GLctx.dbi = GLctx.getExtension("OES_draw_buffers_indexed"))).enableiOES(cap, i);
});
EM_JS(void, web_glDisablei, (unsigned cap, unsigned i), {
    (GLctx.dbi || (GLctx.dbi = GLctx.getExtension("OES_draw_buffers_indexed"))).disableiOES(cap, i);
});
EM_JS(void, web_glColorMaski, (unsigned i, int r, int g, int b, int a), {
    (GLctx.dbi || (GLctx.dbi = GLctx.getExtension("OES_draw_buffers_indexed"))).colorMaskiOES(i, !!r, !!g, !!b, !!a);
});

/* The game runs on the page's main thread (JSPI), so once per frame it
 * suspends here and lets the browser draw and handle input (Module.webFrame:
 * present g_screen, then wait for the next animation frame). No-op when the
 * page sets none. */
EM_ASYNC_JS(void, web_frame_hook, (void), {
    if (Module.webFrame) await Module.webFrame();
});
#endif
