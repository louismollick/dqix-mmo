/* Canvassing without the radio (CONTEXT.md): the MMO layer swaps guest cards
 * between players in the Quester's Rest. A card is the 232-byte guest record
 * the game itself keeps in its guest table and in the save; this file makes
 * the Hero's own card and puts other players' cards into the guest table.
 *
 * What tag mode does (USA addresses; RAM is the same on the European ROM,
 * the main code's functions are not):
 *   Sender: func_ov003_02170d88 sets up canvassing at Erinn's counter. Among
 *     much else (it clears the tag state at 0x020FEFEC and 0x02100044 and
 *     touches the field), it packs the Hero into a 224-byte "air" record:
 *     name, vocation, level, player ID, profile and message (GameState+0x569C,
 *     124 bytes), looks (the hero's data +0x488, 28 bytes), battle records
 *     (24 bytes, packed from the stats at GameState+0x7540) and the shared map.
 *     It can't be called on its own, so card_build() below does the same
 *     packing, calling the game's own functions for the name, the play time
 *     and the completion percentages.
 *   Receiver: func_ov003_02171fe8 turns an air record into a guest record:
 *     the same fields at their guest-record offsets, the map reset to
 *     undiscovered (TreasureMapMetadata::SetDiscoveryState(1),
 *     ClearInitialByteUnknownBit) and bit 26 of the word at +108 set (the
 *     commit below ignores a card without it). card_build() makes the card as
 *     it is after this step.
 *   Commit ("Back to Quester's Rest"): for each new card, func_02098630(guest
 *     table, card, 1, 0). It skips a player ID that is already a guest, takes
 *     a free slot (func_02098a84), copies the card (func_02098834), and sets
 *     the check-in date from the clock, the floor (lounge 1), the order index,
 *     the render style and the two guest counters. Then func_020a03f8 adds the
 *     number of new guests to the "guests canvassed" battle record. inject
 *     does the same calls.
 *
 * Card layout (offsets into the 232 bytes):
 *   0 name (DQIX charset, 0-terminated)  11 bit 7: holding a map; low 7 bits: check-in year - 2000
 *   12 u32: vocation (bits 0-3), floor (4-7), level (8-14), month (15-18), day (19-23)
 *   16 u32: render style (bits 0-1), order index (2-31)   20 player ID (6 bytes)
 *   26 looks (28)   56 battle records (24)   80 shared map (28, a map-list entry)
 *   108 profile (8) and message (116)
 *
 * The game's functions run on its own thread, so this works from the field's
 * frame (func_ov017_02196398, wrapped in wrap.txt): each second in the
 * Quester's Rest it makes the Hero's card again (without a map: the map is
 * added when the card is asked for), and it commits the cards queued since the
 * last frame. The play time is brought up to date only on entering: the
 * game's function for it drops the part of a second since it last ran (as at
 * each of the game's own calls), so calling it every second would lose time.
 * Nothing happens while playing together (every PC runs every player's DS,
 * and they must stay identical in memory).
 *
 * Test (headless, rerunnable): tests/canvass/run.sh <rom.nds> <A.sav> <B.sav>
 *   makes B's card (DQIX_CANVASS_CARD), then boots A in the Quester's Rest
 *   lobby with B's card injected (DQIX_CANVASS_INJECT, together with A's own
 *   card and B's again, which must be skipped), opens Erinn's guestbook,
 *   walks into the lounge and talks to B, dumping frames along the way.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "session.h"
#include "canvass.h"
#include "journal.h"
#include "ghost.h"

#define GAMESTATE   0x020F33D8u   /* GameState (func_0200f398) */
#define PLACE       0x020FB3F0u   /* func_02012fe4: the map the Hero is on (u16), the guests at +0x840 */
#define GUESTS      (PLACE + 0x840u)              /* 30 guest records */
#define GUEST_MAX   30
#define NEW_GUESTS  (GUESTS + 0x1B68u)            /* the commit's list of this round's new guests (3, then a count) */
#define STATS       (GAMESTATE + 0x7540u)         /* battle records, 0xB0 bytes */
#define PROFILE     (GAMESTATE + 0x569Cu)         /* profile and message, 124 bytes */
#define PLAYER_ID   (GAMESTATE + 0x74FEu)         /* 6 bytes */
#define MULTI_TIME  (GAMESTATE + 0x7AC0u)         /* multiplayer time (func_020ac0b4 copies it) */
#define MAP_COUNT   0x020F98CCu                   /* the Hero's treasure maps: count (u8), then 28 bytes each */
#define MAPS        0x020F98CEu
#define MAP_SIZE    28
#define LOBBY       50101                         /* map numbers: Erinn's counter, lounge 1 */
#define LOUNGE      50102

/* The game's functions (USA main code) */
#define FN_NAME          0x02052a10u   /* (hero) -> its name in the DQIX charset */
#define FN_PLAYTIME      0x020ac4f8u   /* (0): adds the play time since its last call to the battle records */
#define FN_PCT_A         0x020a0870u   /* (records) -> a completion percentage (four of them) */
#define FN_PCT_B         0x020a08a4u
#define FN_PCT_C         0x020a08d8u
#define FN_PCT_D         0x020a090cu
#define FN_ADD_GUEST     0x02098630u   /* (guest table, card, count it, rearrange floors) -> 1 if added */
#define FN_ADD_CANVASSED 0x020a03f8u   /* (records, n): guests canvassed += n */

static uint8_t g_card[CANVASS_CARD_SIZE];          /* the Hero's card, no map */
static int g_card_ok;
static unsigned long long g_card_frame;
static uint8_t g_queue[GUEST_MAX][CANVASS_CARD_SIZE];
static int g_queued;

static void rd(uint32_t a, uint8_t* out, int n) { for (int i = 0; i < n; i++) out[i] = mem_read8(a + (uint32_t)i); }
static uint32_t get32(const uint8_t* p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static void put32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

/* Calls a game function from the field's frame (arguments in r0-r3, the stack
 * below sp), and leaves the registers as they were. */
static uint32_t call(Cpu* c, uint32_t sp, uint32_t fn, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3) {
    Cpu saved = *c;
    c->r[0] = r0; c->r[1] = r1; c->r[2] = r2; c->r[3] = r3; c->r[13] = sp;
    dispatch_call(c, fn, 0);
    uint32_t r = c->r[0];
    *c = saved;
    return r;
}

/* The Hero: func_0200fdcc(GameState) -> object, [object + 0x150] -> its data. */
static uint32_t hero_object(void) {
    uint32_t i = mem_read32(GAMESTATE + 0x3ACu);
    return i < 0xE9 ? mem_read32(GAMESTATE + 8 + 4 * i) : 0;
}

/* The Hero's card as func_ov003_02170d88 packs it and func_ov003_02171fe8
 * unpacks it, without a map. */
static int card_build(Cpu* c, uint32_t sp, uint8_t* card, int playtime) {
    uint32_t hero = hero_object(), d = hero ? mem_read32(hero + 0x150) : 0;
    if (!d) return 0;
    memset(card, 0, CANVASS_CARD_SIZE);
    uint32_t name = call(c, sp, FN_NAME, hero, 0, 0, 0);
    for (int i = 0; i < 10 && (card[i] = mem_read8(name + (uint32_t)i)); i++) {}
    uint32_t voc = mem_read32(d + 0x950) & 0xFF;
    uint32_t level = mem_read16(d + 0x16C + 2 * voc);
    put32(card + 12, (voc & 0xF) | (level & 0x7F) << 8);
    rd(PLAYER_ID, card + 20, 6);
    rd(d + 0x488, card + 26, 28);
    rd(PROFILE, card + 108, 124);
    put32(card + 108, get32(card + 108) | 1u << 26);

    /* battle records: six bit-packed words from the stats (02170e40-021710c0) */
    if (playtime) call(c, sp, FN_PLAYTIME, 0, 0, 0, 0);
    uint8_t s[0xB0]; rd(STATS, s, sizeof s);
    uint32_t s0 = s[0] | s[1] << 8, s4 = s[4] | s[5] << 8;
    uint32_t s8 = get32(s + 8), sc = get32(s + 0xC), s10 = get32(s + 0x10);
    uint32_t w0 = (s0 & 0x3FFF) | (mem_read32(MULTI_TIME) & 0x1FFFF) << 14 | 1u << 31;
    uint32_t w1 = (s4 & 0x3FFF) | (s8 & 0x1FFFF) << 14;
    uint32_t w2 = (s[2] & 0x7Fu) | (s[6] & 0x7Fu) << 7
                | (call(c, sp, FN_PCT_A, STATS, 0, 0, 0) & 0x7F) << 14
                | (call(c, sp, FN_PCT_B, STATS, 0, 0, 0) & 0x7F) << 21;
    uint32_t w3 = (s10 & 0x1FF) | (sc >> 14 & 0x3FFF) << 10 | (call(c, sp, FN_PCT_C, STATS, 0, 0, 0) & 0x7F) << 24;
    uint32_t w4 = (s8 >> 24) | (s10 >> 9 & 0x3FFF) << 9 | (call(c, sp, FN_PCT_D, STATS, 0, 0, 0) & 0x7F) << 23;
    uint32_t title = (uint32_t)((int32_t)(mem_read32(PROFILE + 4) << 2) >> 21);
    uint8_t* r = card + 56;
    put32(r, w0); put32(r + 4, w1); put32(r + 8, w2); put32(r + 12, w3); put32(r + 16, w4);
    r[20] = (uint8_t)title; r[21] = (uint8_t)(title >> 8);
    r[22] = (uint8_t)((mem_read8(d + 0x49C) & 1) | (mem_read8(d + 0x186 + voc) & 0xF) << 1);
    r[23] = mem_read8(d + 0x56A);
    return 1;
}

/* A map the Hero can share: one they have cleared (discovery state 3). */
static int map_shareable(int i) {
    if (i < 0 || i >= mem_read8(MAP_COUNT)) return 0;
    return (mem_read8(MAPS + (uint32_t)(i * MAP_SIZE)) & 7) == 4;
}

/* The shared copy is undiscovered again (SetDiscoveryState(1),
 * ClearInitialByteUnknownBit), as the receiver makes it. */
static void map_reset(uint8_t* m) { m[0] = (uint8_t)((m[0] & 0xD8) | 1); }

int canvass_card(uint8_t* out, int map) {
    if (!g_card_ok || !canvass_in_rest()) return 0;
    if (map >= 0 && !map_shareable(map)) return 0;
    memcpy(out, g_card, CANVASS_CARD_SIZE);
    if (map >= 0) {
        rd(MAPS + (uint32_t)(map * MAP_SIZE), out + 80, MAP_SIZE);
        map_reset(out + 80);
        out[11] |= 0x80;
    }
    return 1;
}

int canvass_in_rest(void) {
    uint16_t m = mem_read16(PLACE);
    return m == LOBBY || m == LOUNGE;
}

uint64_t canvass_player_id(void) {
    uint64_t id = 0;
    for (int i = 5; i >= 0; i--) id = id << 8 | mem_read8(PLAYER_ID + (uint32_t)i);
    return id;
}

/* 1 if this card is the Hero's own or a guest's already */
static int known(const uint8_t* card) {
    uint8_t id[6];
    rd(PLAYER_ID, id, 6);
    if (!memcmp(id, card + 20, 6)) return 1;
    for (int k = 0; k < GUEST_MAX; k++) {
        uint32_t g = GUESTS + (uint32_t)(k * CANVASS_CARD_SIZE);
        if (!(mem_read32(g + 16) & 3)) continue;         /* empty slot */
        rd(g + 20, id, 6);
        if (!memcmp(id, card + 20, 6)) return 1;
    }
    for (int k = 0; k < g_queued; k++) if (!memcmp(g_queue[k] + 20, card + 20, 6)) return 1;
    return 0;
}

/* A shared map the game could have made (TreasureMapMetadata's
 * InitialiseAsNonLegacyMap and InitialiseAsLegacyBossMap, dqix-decomp): a
 * regular map (type 1) of quality 2-248, or a legacy boss's (type 2), boss
 * 1-13 at level 1-99; at a location 1-150. Only a cleared map is shared, so
 * it carries who found and who cleared it: a nameless one would pass for a
 * grotto boss's fresh drop (the server's treasure-map registry credits
 * those, apps/server/src/registry.ts). */
static int map_ok(const uint8_t* m) {
    int type = m[0] >> 3 & 3, location = m[21], quality = m[23], level = m[24];
    if (location < 1 || location > 150 || !m[1] || !m[11]) return 0;
    if (type == 1) return quality >= 2 && quality <= 248;
    return type == 2 && quality >= 1 && quality <= 13 && level >= 1 && level <= 99;
}

/* Whether a card from the network is one the game could have made: a name
 * of at most 10 characters, a vocation and level it has, a look it can build
 * (ghost.c). A map it couldn't have made is dropped, the rest kept. */
static int card_ok(uint8_t* card) {
    uint32_t w = get32(card + 12);
    int vocation = w & 0xF, level = w >> 8 & 0x7F;
    if (!card[0] || !memchr(card, 0, 11) || vocation > 12 || level < 1 || level > 99 || !ghost_look_ok(card + 26)) return 0;
    card[116 + 56] = 0;                                /* the message (116, 57 bytes) always ends */
    if (card[11] & 0x80 && !map_ok(card + 80)) {
        card[11] &= 0x7F;
        memset(card + 80, 0, MAP_SIZE);
    }
    return 1;
}

int canvass_inject(const uint8_t* card) {
    if (g_queued == GUEST_MAX || known(card)) return 0;
    memcpy(g_queue[g_queued], card, CANVASS_CARD_SIZE);
    if (!card_ok(g_queue[g_queued])) return 0;
    journal_canvass_inject(card);                      /* taken: the shadow hands in the same card (journal.c); one not taken changes nothing */
    g_queued++;
    return 1;
}

/* Commits the queued cards as "Back to Quester's Rest" does. */
static void commit(Cpu* c, uint32_t sp) {
    uint32_t at = sp + 0x100;                          /* the card, in the DS's memory */
    int added = 0;
    for (int i = 0; i < 3; i++) mem_write32(NEW_GUESTS + 4 * (uint32_t)i, 0xFFFFFFFFu);   /* func_ov003_0216fb6c */
    mem_write32(NEW_GUESTS + 12, 0);
    for (int k = 0; k < g_queued; k++) {
        uint8_t* card = g_queue[k];
        map_reset(card + 80);                          /* as the receiver does */
        put32(card + 108, get32(card + 108) | 1u << 26);
        for (int i = 0; i < CANVASS_CARD_SIZE; i++) mem_write8(at + (uint32_t)i, card[i]);
        int ok = (int)call(c, sp, FN_ADD_GUEST, GUESTS, at, 1, 0);
        added += ok;
        LOG_INFO("canvass: player %02x%02x%02x%02x%02x%02x %s\n", card[25], card[24], card[23], card[22], card[21], card[20],
                 ok ? "checked in" : "not checked in");
    }
    for (int i = 0; i < 3; i++) mem_write32(NEW_GUESTS + 4 * (uint32_t)i, 0xFFFFFFFFu);
    mem_write32(NEW_GUESTS + 12, 0);
    if (added) call(c, sp, FN_ADD_CANVASSED, STATS, (uint32_t)added, 0, 0);
    g_queued = 0;
}

/* tests: DQIX_CANVASS_CARD=file[:map] writes the Hero's card (sharing that
 * map, or the first one that can be shared) once in the Quester's Rest;
 * DQIX_CANVASS_INJECT=file,file... injects those cards there. */
static void test_hooks(void) {
    static int done;
    if (done || !g_card_ok || !canvass_in_rest()) return;
    done = 1;
    const char* e = getenv("DQIX_CANVASS_CARD");
    if (e) {
        char path[512]; int map = -1;
        snprintf(path, sizeof path, "%s", e);
        char* colon = strrchr(path, ':');
        if (colon) { *colon = 0; map = atoi(colon + 1); }
        for (int i = 0; map < 0 && i < mem_read8(MAP_COUNT); i++) if (map_shareable(i)) map = i;
        uint8_t card[CANVASS_CARD_SIZE];
        FILE* f = canvass_card(card, map) ? fopen(path, "wb") : NULL;
        if (f) { fwrite(card, 1, sizeof card, f); fclose(f); }
        LOG_INFO("canvass: %s my card (map %d) to %s\n", f ? "wrote" : "could not write", map, path);
    }
    if ((e = getenv("DQIX_CANVASS_INJECT"))) {
        char list[2048]; snprintf(list, sizeof list, "%s", e);
        for (char* p = strtok(list, ","); p; p = strtok(NULL, ",")) {
            uint8_t card[CANVASS_CARD_SIZE];
            FILE* f = fopen(p, "rb");
            size_t n = f ? fread(card, 1, sizeof card, f) : 0;
            if (f) fclose(f);
            int ok = n == sizeof card && canvass_inject(card);
            LOG_INFO("canvass: inject %s: %s\n", p, ok ? "queued" : "skipped");
        }
    }
}

/* func_ov017_02196398(field): the field, once a frame */
void wrap_field_frame_orig(Cpu* c);
void wrap_field_frame(Cpu* c) {
    wrap_field_frame_orig(c);
    if (session_running() || session_hidden()) return;
    uint32_t sp = c->r[13] - 0x200;                    /* scratch: the 0x200 bytes below the stack */
    if (!canvass_in_rest()) g_card_ok = 0;
    else if (!g_card_ok || g_frame - g_card_frame >= 60) {
        g_card_ok = card_build(c, sp, g_card, !g_card_ok);
        g_card_frame = g_frame;
    }
    test_hooks();
    if (g_queued) commit(c, sp);
}
