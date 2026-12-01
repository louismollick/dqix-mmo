/* Auto-save: the game's own Quick Save (field menu, Misc. > Quick Save),
 * made by the engine without the menu, its messages or its return to the
 * title screen.
 *
 * The menu's Quick Save runs Save_WriteStep (func_020aad1c) with
 * intermission 1 for about 220 frames: it reads slot 1 of the card into its
 * buffer, has the game serialize itself into it (func_020a9eb8), then writes
 * it back to slot 1 page by page. Only the card writing is slow, and while
 * it runs a door or a warp the player takes waits for it, which a menu never
 * meets but an auto-save would. So we do the same three steps in one frame:
 * the card's slot 1 copied into the game's buffer, the game's own
 * serializer, and the result stored into the card at once (backup_store).
 * The card ends up as after the menu's Quick Save: slot 1 a sealed quick
 * save with the party's map, position and facing (its Warp block), slot 0
 * (the church's adventure log) untouched. The title screen then offers
 * "Load quick save data", which resumes on that spot and copies slot 0 back
 * over slot 1, as on a DS.
 *
 * When (autosave_field, the field's frame): not in a Visit; the card holds a
 * church save (slot 0), so never in the prologue; the game's own refusal in multiplayer (the menu's message 4703) doesn't
 * apply; free to walk for FREE_FRAMES in a row; no character model being
 * built on the field (see BUFFER); and since the last quick
 * save a new map (the first one after loading counts: a resumed quick save
 * is gone from the card, "Creating backup"), a battle ended, or
 * EVERY_FRAMES passed. (The game's own saves, a Confession or the menu's
 * Quick Save, are made in dialogue or a menu, never while free to walk.) The
 * page can also ask for one now (autosave_request, before a Visit); when
 * it can't be made (no church save yet, refused, or the serializer failed)
 * that is counted too (autosave_failed), so the page doesn't wait for it.
 *
 *   DQIX_AUTOSAVE_LOG=1   one line per quick save on stderr (tests) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "session.h"
#include "autosave.h"
#include "journal.h"
#include "ghost.h"

#define GAMESTATE   0x020F33D8u
#define CARD_STATE  (GAMESTATE + 0x5CC8u) /* the serializer sets it; put back as it was after ours */
#define SERIALIZE   0x020A9EB8u   /* (task, image, flags, intermission): 0 on failure */
#define IMAGE       0x0211E33Cu   /* what the menu passes Save_WriteStep */
/* Save_WriteStep's slot buffer: card 0x8000.. read into it. It isn't the
 * save's alone: building a character's model loads its part files through
 * it too (a Ghost's look, ghost.c, or a party member's), over a few dozen
 * frames. A quick save in the middle of a build overwrites them, and the
 * build ends without a model, so none is made while one is queued
 * (ghost_field_building). The menu's Quick Save never meets one. */
#define BUFFER      (IMAGE + 0x1Cu + 0x29000u)
#define BUFFER_PTR  0x02108E00u   /* where Save_WriteStep tells the serializer the buffer is */
#define SLOT1       0x8000u
#define SLOT_BYTES  0x6FE4u       /* read from the slot's start, written back from +0x10 */
#define LINK_STATE  0x0202AE18u   /* the menu's multiplayer check: func_0202b7d8(func_0202ae18()) */
#define IN_MULTIPLAYER 0x0202B7D8u

#define FIELD_PTR   0x020F33E0u   /* the field's interface parts: 0 until a save is loaded */
#define PLACE       0x020FB3F0u   /* the Map (u16) */
#define WALK_FLAG   0x02109DA4u   /* 1 free to walk, 2 in dialogue and menus */
#define MSG_WINDOW  0x0210781Cu   /* the message window; its +0x9a0 state, 0 closed */
#define NOT_BATTLE  0x02116CC5u   /* 1 on the field and in towns, 0 from an encounter to the battle's end */
#define FREE_FRAMES 30
#define EVERY_FRAMES (5 * 60 * 60)  /* 5 minutes at 60 fps */

static struct {
    int wanted;             /* something to save since the last quick save */
    int asked;              /* the page asked for one */
    unsigned map;           /* the Map at the last check */
    int battle;             /* in a battle at the last check */
    int free;               /* frames free to walk in a row */
    uint64_t last;          /* the frame of the last quick save */
    uint32_t done;          /* quick saves written */
    uint32_t failed;        /* asked for and couldn't be made */
    int log;
} Q = { .log = -1 };

void autosave_request(void) { Q.asked = 1; journal_quick_save(); }
uint32_t autosave_count(void) { return Q.done; }
uint32_t autosave_failed(void) { return Q.failed; }

static uint32_t call(Cpu* c, uint32_t fn, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3) {
    c->r[0] = r0; c->r[1] = r1; c->r[2] = r2; c->r[3] = r3;
    dispatch_call(c, fn, 0);
    return c->r[0];
}

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22); }

/* Free to walk: no dialogue, menu or battle (the walk flag is 2 in all three). */
static int free_to_walk(void) {
    uint32_t win = mem_read32(MSG_WINDOW);
    int msg = is_ram(win) ? (int)mem_read32(win + 0x9a0) : 0;
    return mem_read8(WALK_FLAG) == 1 && msg == 0;
}

/* Once a frame (input.c): battles end even where the field's frame doesn't run. */
void autosave_frame(void) {
    int battle = mem_read8(NOT_BATTLE) == 0;
    if (Q.battle && !battle) Q.wanted = 1;
    Q.battle = battle;
}

/* The quick save, in one frame: 1 if the card has it. */
static int quick_save(Cpu* c) {
    uint32_t size;
    const uint8_t* card = backup_image(&size);
    if (size < SLOT1 + 0x8000u) return 0;
    uint8_t* buf = &g_main_ram[BUFFER - 0x02000000u];
    memcpy(buf, card + SLOT1, SLOT_BYTES);           /* what serializing doesn't rewrite stays the card's */
    uint32_t task = (c->r[13] - 64) & ~7u;           /* Save_WriteStep's task: the buffer at +4 */
    c->r[13] = task - 64;
    mem_write32(task, 0);
    mem_write32(task + 4, BUFFER);
    uint8_t card_state = mem_read8(CARD_STATE);
    mem_write32(BUFFER_PTR, BUFFER);
    uint32_t ok = call(c, SERIALIZE, task, IMAGE, 0, 1);
    mem_write32(BUFFER_PTR, 0);
    mem_write8(CARD_STATE, card_state);
    if (!ok) return 0;
    backup_store(SLOT1 + 0x10u, buf + 0x10u, SLOT_BYTES);
    return 1;
}

void autosave_field(Cpu* c, uint32_t field) {
    if (Q.log < 0) { const char* e = getenv("DQIX_AUTOSAVE_LOG"); Q.log = e && atoi(e) == 1; }
    if (session_running()) return;          /* a Visit: its ending saves (and the game refuses quick saves there) */
    unsigned map = mem_read16(PLACE);
    if (map != Q.map) { Q.map = map; Q.wanted = 1; }
    if (g_frame - Q.last >= EVERY_FRAMES) Q.wanted = 1;
    Q.free = free_to_walk() ? Q.free + 1 : 0;
    if (!(Q.wanted || Q.asked) || Q.free < FREE_FRAMES || !is_ram(mem_read32(FIELD_PTR))) return;
    if (ghost_field_building(field)) return;                /* after it (see BUFFER): a build takes under a second */
    uint32_t size;
    const uint8_t* card = backup_image(&size);
    Cpu saved = *c;
    int can = size >= 0x10000u && card[21] == 1            /* a church save (slot 0's "exists" byte) */
        && call(c, IN_MULTIPLAYER, call(c, LINK_STATE, 0, 0, 0, 0), 0, 0, 0) == 0;
    int ok = can && quick_save(c);
    *c = saved;
    if (!ok && Q.asked) Q.failed++;                         /* the page goes on without it */
    Q.asked = 0;
    if (!can) return;                                       /* the next change of map or battle tries again */
    Q.wanted = 0; Q.last = g_frame;
    if (ok) Q.done++;
    if (Q.log) fprintf(stderr, "autosave f%llu: %s on map %u\n", (unsigned long long)g_frame, ok ? "quick save" : "FAILED", map);
}
