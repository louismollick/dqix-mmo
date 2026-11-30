/* Battle now (tests): a battle on the field, started by the game itself.
 *
 * The nearest monster roaming the field is put right in front of the Hero,
 * facing it, so the game's own encounter check (func_ov017_02196430, see the
 * DQIX wiki's Encounters) finds them touching on its next pass and does the
 * rest as when the Hero walks into one: the surprise roll, the battle's
 * setup, the transition, the battle. A RAM write at the start of a frame,
 * from this console's RAM only: deterministic on one machine (it uses libm's
 * sin/cos, which may differ in the last bit between platforms: a test tool).
 *
 *   DQIX_BATTLE=frame        battle_now() at that frame (one console, or every console of a session)
 *   DQIX_VISIT_TEST="...:battle@0"   in a Visit, once everyone has arrived (visit_test.c)
 *
 * Only where monsters roam (a field or dungeon; none in towns): elsewhere it
 * says so and does nothing. Logs "battle cK fF: ..." lines, "in battle" and
 * "over" as the battle it asked for starts and ends (tests read them). DQIX_WARP (below)
 * takes the party to a field first, e.g. from a Visit's Quester's Rest.
 *
 * RAM (USA; dqix-decomp's GameState.h / Object3D.h, ghost.c): GameState
 * 0x020F33D8 holds 0xe9 object pointers at +8 and the Hero's index at
 * +0x3AC. An object's u16 at +0 has bit 0x20 on a monster out of battle
 * (GetMaybeFieldMonsterByIndex); its position is at +0x44 (fx32 x, y, z),
 * its facing at +0x54 (fx32 radians). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "nds.h"
#include "session.h"
#include "battle_now.h"

#define GAMESTATE   0x020F33D8u
#define OBJECTS     (GAMESTATE + 8u)
#define NOBJECTS    0xe9
#define HERO_INDEX  (GAMESTATE + 0x3ACu)
#define ON_FIELD    0x20        /* a monster roaming, out of battle */
#define AHEAD       (int32_t)(0.6 * 4096)   /* how far in front of the Hero (fx32) */

static int g_watch;             /* battle_now() asked for a battle: 1, then 2 in it */

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22); }
static uint32_t object(int i) { uint32_t o = mem_read32(OBJECTS + 4u * (uint32_t)i); return is_ram(o) ? o : 0; }

static void say(const char* what) { fprintf(stderr, "battle c%d f%llu: %s\n", session_console(), (unsigned long long)g_frame, what); }

int battle_now(void) {
    int hi = (int)mem_read32(HERO_INDEX);
    uint32_t hero = hi >= 0 && hi < NOBJECTS ? object(hi) : 0;
    if (!hero) { say("no Hero"); return 0; }
    int32_t hx = (int32_t)mem_read32(hero + 0x44), hz = (int32_t)mem_read32(hero + 0x4C);
    uint32_t best = 0; double bd = 0;
    for (int i = 0; i < NOBJECTS; i++) {
        uint32_t o = object(i);
        if (!o || o == hero || !(mem_read16(o) & ON_FIELD)) continue;
        double dx = (int32_t)mem_read32(o + 0x44) - hx, dz = (int32_t)mem_read32(o + 0x4C) - hz, d = dx * dx + dz * dz;
        if (!best || d < bd) { best = o; bd = d; }
    }
    if (!best) { say("no monster on this map"); return 0; }
    /* in front of the Hero, facing it (fx32 radians; the facing's direction
     * as the game measures it: +z at 0, +x at pi/2) */
    double f = (int32_t)mem_read32(hero + 0x54) / 4096.0;
    mem_write32(best + 0x44, (uint32_t)(hx + (int32_t)lround(AHEAD * sin(f))));
    mem_write32(best + 0x48, mem_read32(hero + 0x48));
    mem_write32(best + 0x4C, (uint32_t)(hz + (int32_t)lround(AHEAD * cos(f))));
    mem_write32(best + 0x54, (uint32_t)(int32_t)lround(fmod(f + M_PI, 2 * M_PI) * 4096.0));
    say("a monster in front of the Hero");
    g_watch = 1;
    return 1;
}

/* After battle_now(): the battle starting and ending, for tests. INFERRED
 * from RAM diffs: this byte is 1 on the field and in towns (menus and
 * lines included) and 0 from the encounter to the battle's end, and while
 * a map loads; so it is only watched once a battle was asked for. */
#define NOT_BATTLE  0x02116CC5u

/* Tests: DQIX_BATTLE=frame, and the battle's start and end (input.c, once a frame). */
void battle_now_frame(void) {
    static long long at = -2;
    if (at == -2) { const char* e = getenv("DQIX_BATTLE"); at = e ? atoll(e) : -1; }
    if ((long long)g_frame == at) battle_now();
    if (!g_watch) return;
    int in = mem_read8(NOT_BATTLE) == 0;
    if (g_watch == 1 && in) { g_watch = 2; say("in battle"); }
    else if (g_watch == 2 && !in) { g_watch = 0; say("over"); }
}

int place_hero(int32_t x, int32_t y, int32_t z) {
    int hi = (int)mem_read32(HERO_INDEX);
    uint32_t hero = hi >= 0 && hi < NOBJECTS ? object(hi) : 0;
    if (!hero) return 0;
    mem_write32(hero + 0x44, (uint32_t)x); mem_write32(hero + 0x48, (uint32_t)y); mem_write32(hero + 0x4C, (uint32_t)z);
    return 1;
}

/* ---------------------------------------------------------------- warp
 * The party to a map's start point (the Visit bot; tests), the way the game sends it on
 * after a wipe-out (func_ov017_0219bfb4(2, map), DQIX wiki "Travel"), from
 * the field's own frame (transmog.c's wrap_party_frame, the game's thread).
 * DQIX_WARP=frame,map, or warp_to() (visit_test.c's "warp=map"). */
static int g_warp_map;

void warp_to(int map) { g_warp_map = map; }

void battle_now_field(Cpu* c) {
    static long long at = -2; static int map;
    if (at == -2) { const char* e = getenv("DQIX_WARP"); if (!e || sscanf(e, "%lld,%d", &at, &map) != 2) at = -1; }
    if (at >= 0 && (long long)g_frame >= at) { g_warp_map = map; at = -1; }
    if (!g_warp_map) return;
    char what[48]; snprintf(what, sizeof what, "warp to %d", g_warp_map); say(what);
    Cpu saved = *c;
    c->r[0] = 2; c->r[1] = (uint32_t)g_warp_map;
    dispatch_call(c, 0x0219BFB4u, 0);
    *c = saved;
    g_warp_map = 0;
}
