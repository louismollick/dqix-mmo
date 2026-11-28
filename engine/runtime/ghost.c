/* Ghosts (CONTEXT.md): other players on the same Map, drawn in this game by
 * the game's own character drawing, without becoming part of the game.
 *
 * The MMO layer (the page, through web_export.c) reads the Hero with
 * ghost_read_hero() and sends it to the Map room; it writes everyone else
 * into g_ghosts each frame, and reads back where their nameplates go.
 *
 * The Hero (USA addresses; layouts from the dqix-decomp's Object3D.h, checked
 * in RAM): GameState 0x020F33D8 holds the object table at +8 and the Hero's
 * index in it at +0x3AC. A GameObject starts with an Object3D:
 *   +0x08 Model3D*            +0x10 active AnimationPackage*
 *   +0x14 its active entry    +0x18 animation index (s8)
 *   +0x1c animation time      +0x20 the time a frame earlier (fx32 frames)
 *   +0x2c blend from the previous animation
 *   +0x44 position (fx32 x, y, z)   +0x54 facing (fx32 radians)
 *   +0x150 the live character data: +0x3c name, +0x488 the 28-byte look
 *     (10 part halfwords, sex/skin/eyes, hair colour, sleeves, build),
 *     +0x16c level per vocation (13 halfwords), +0x950 current vocation.
 * An AnimationPackage: +0 its id (bits 1-8), +4 its first entry, +8 the
 * number of entries (u16). An entry is 0x24 bytes: name, ..., +0x10 start,
 * +0x14 end (fx32 frames; the time runs from 0 to end - start and loops).
 * The Map: u16 at 0x020FB3F0. Free to walk: byte 0x02109DA4 == 1 (2 in
 * dialogue and menus).
 *
 * Drawing: func_ov017_0218eafc(field, object index) draws one party member
 * on the field, whole: the body and the parts the game hangs on its bones
 * (face, hair, weapon, shield: Object3Ds next to the GameObject in RAM). It
 * is wrapped (wrap.txt). When the game draws the Hero, each Ghost is drawn
 * first: the Hero's object and its parts (WINDOW bytes) are saved, the
 * Ghost's pose is written in, the real draw runs, and everything is put back
 * byte for byte. The Hero's real draw comes last, so what the game may read
 * afterwards (bone matrices) is the Hero's. Ghosts get the game's own model,
 * skeleton, animation, lighting and depth testing against the scenery, and
 * add no game object, so nothing in the game can see them.
 *
 * Every Ghost wears the Hero's own look for now (only one model exists); the
 * look is read and sent so another model can be built for it later.
 *
 * Drawing a Ghost takes about 130k ARM9 cycles (mostly GXFIFO DMA). That
 * must not cost the game DS time, or Ghosts would slow it down, so while one
 * is drawn the ARM9's syncs are free (g_ghost_free_syncs, dispatch.c). They
 * still deliver interrupts: the draw waits on DMA completions. The budget is
 * limited, in case the draw ever waits on time itself.
 *
 * Nameplates: each Ghost's head is projected with the field camera
 * (0x0210A05C, world to camera, 4x3) and the geometry engine's projection,
 * and the page draws the names there. They follow the 3D picture: the
 * positions of the Ghosts drawn into a picture are shown when it is swapped.
 */
#include <string.h>
#include "nds.h"
#include "session.h"
#include "ghost.h"

#define GAMESTATE   0x020F33D8u
#define PLACE       0x020FB3F0u
#define WALK_FLAG   0x02109DA4u
#define CAMERA_MTX  0x0210A05Cu
#define WINDOW      0x2100u           /* the Hero's GameObject and its part objects */
#define SYNCS       512               /* free 512-cycle syncs per Ghost: 4x what one needs */
#define POLY_LIMIT  1400              /* no more Ghosts past this many polygons (the DS has 2048): leave the Hero and the rest of the scene room */
#define NAME_Y      (int32_t)(1.8 * 4096)   /* the nameplate, above the feet */

_Static_assert(sizeof(GhostPose) == 32 && sizeof(Ghost) == 48 && sizeof(GhostHero) == 88,
               "the page reads and writes these (apps/web/src/game/ghosts.ts)");

Ghost g_ghosts[GHOST_MAX];
int g_ghost_free_syncs;

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22); }

static uint32_t hero_index(void) { return mem_read32(GAMESTATE + 0x3ACu); }
/* The Hero's GameObject with its model, or 0. */
static uint32_t hero_object(void) {
    uint32_t i = hero_index();
    uint32_t o = i < 0xE9 ? mem_read32(GAMESTATE + 8 + 4 * i) : 0;
    return is_ram(o) && is_ram(mem_read32(o + 8)) && o + WINDOW <= 0x02000000u + MAIN_RAM_SIZE ? o : 0;
}

static int pkg_id(uint32_t pkg) { return (int)((mem_read32(pkg) >> 1) & 0xFF); }

/* The entry of animation `anim` in a package, or 0 if it has none. */
static uint32_t anim_entry(uint32_t pkg, int anim) {
    if (!is_ram(pkg) || anim < 0 || anim >= (int)mem_read16(pkg + 8)) return 0;
    uint32_t e = mem_read32(pkg + 4) + 0x24u * (uint32_t)anim;
    return is_ram(e) && mem_read32(e + 0x14) > mem_read32(e + 0x10) ? e : 0;
}
static int32_t anim_length(uint32_t e) { return (int32_t)(mem_read32(e + 0x14) - mem_read32(e + 0x10)); }

int ghost_read_hero(GhostHero* h) {
    memset(h, 0, sizeof *h);
    uint32_t o = hero_object(), d = o ? mem_read32(o + 0x150) : 0;
    if (!is_ram(d)) return 0;
    h->map = mem_read16(PLACE);
    h->free = mem_read8(WALK_FLAG) == 1;
    GhostPose* p = &h->pose;
    p->x = (int32_t)mem_read32(o + 0x44); p->y = (int32_t)mem_read32(o + 0x48); p->z = (int32_t)mem_read32(o + 0x4C);
    p->facing = (int32_t)mem_read32(o + 0x54);
    uint32_t pkg = mem_read32(o + 0x10);
    p->pkg = is_ram(pkg) ? pkg_id(pkg) : -1;
    p->anim = (int8_t)mem_read8(o + 0x18);
    p->time = (int32_t)mem_read32(o + 0x1C);
    uint32_t e = anim_entry(pkg, p->anim);
    if (e) {
        int32_t len = anim_length(e);
        p->step = ((p->time - (int32_t)mem_read32(o + 0x20)) % len + len) % len;
    }
    for (int i = 0; i < GHOST_LOOK_SIZE; i++) h->look[i] = mem_read8(d + 0x488 + (uint32_t)i);
    for (int i = 0; i < GHOST_NAME_SIZE - 1 && (h->name[i] = (char)mem_read8(d + 0x3C + (uint32_t)i)); i++) {}
    h->vocation = mem_read8(d + 0x950);
    h->level = h->vocation < 13 ? mem_read16(d + 0x16C + 2 * (uint32_t)h->vocation) : 0;
    return 1;
}

/* ---------------------------------------------------------------- nameplates */
typedef struct { int on, x, y; } Plate;
static Plate g_plates[GHOST_MAX];     /* the picture being drawn */
static int g_field_drawn;             /* the Hero was drawn on the field since the last swap */
void gpu3d_get_proj(int32_t out[16]);

/* Where a point above the Ghost's feet lands in the 3D picture (256x192), or
 * off when outside it. ghost_swap then adds the screen the 3D is on, so a
 * point just past the picture's edge must not count: it would land on the
 * other screen (a name drawn over the top screen's party bar). */
static Plate project(const GhostPose* p) {
    int32_t w[3] = { p->x, p->y + NAME_Y, p->z }, proj[16];
    double v[3], clip[4];
    for (int c = 0; c < 3; c++) {
        v[c] = (int32_t)mem_read32(CAMERA_MTX + 36 + 4 * (uint32_t)c) / 4096.0;
        for (int k = 0; k < 3; k++) v[c] += w[k] / 4096.0 * (int32_t)mem_read32(CAMERA_MTX + 12 * (uint32_t)k + 4 * (uint32_t)c) / 4096.0;
    }
    gpu3d_get_proj(proj);
    for (int c = 0; c < 4; c++) clip[c] = (v[0] * proj[c] + v[1] * proj[4 + c] + v[2] * proj[8 + c] + proj[12 + c]) / 4096.0;
    if (clip[3] <= 0.01) return (Plate){ 0, 0, 0 };
    double x = (clip[0] / clip[3] + 1) * 128, y = (1 - clip[1] / clip[3]) * 96;
    if (x < 0 || x >= 256 || y < 0 || y >= 192) return (Plate){ 0, 0, 0 };
    return (Plate){ 1, (int)x, (int)y };
}

/* The picture finished is the one drawn since the last swap. A swap without
 * a field draw in it (the field draws at 30 fps) keeps the last plates. */
void ghost_swap(void) {
    if (!g_field_drawn && mem_read8(WALK_FLAG) == 1) return;
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    int bottom = !(pow >> 15 & 1);                              /* POWCNT1: the 3D is on the bottom screen (as gpu2d.c) */
    for (int g = 0; g < GHOST_MAX; g++) {
        g_ghosts[g].plate_on = g_plates[g].on; g_ghosts[g].plate_x = g_plates[g].x;
        g_ghosts[g].plate_y = g_plates[g].y + (bottom ? 192 : 0);
    }
    memset(g_plates, 0, sizeof g_plates);
    g_field_drawn = 0;
}

/* ---------------------------------------------------------------- drawing */
/* Writes a Ghost's pose into the Hero's object. Its animation is looked up in
 * the package the Hero has now; one it doesn't have stands instead. */
static void pose_hero(uint32_t o, const GhostPose* p) {
    mem_write32(o + 0x44, (uint32_t)p->x); mem_write32(o + 0x48, (uint32_t)p->y); mem_write32(o + 0x4C, (uint32_t)p->z);
    mem_write32(o + 0x54, (uint32_t)p->facing);
    uint32_t pkg = mem_read32(o + 0x10);
    int anim = is_ram(pkg) && p->pkg == pkg_id(pkg) && anim_entry(pkg, p->anim) ? p->anim : 0;
    uint32_t e = anim_entry(pkg, anim);
    if (!e) return;
    int32_t len = anim_length(e), t = (p->time % len + len) % len;
    mem_write32(o + 0x14, e); mem_write8(o + 0x18, (uint8_t)anim);
    mem_write32(o + 0x1C, (uint32_t)t); mem_write32(o + 0x20, (uint32_t)t);
    mem_write32(o + 0x2C, 0);                                   /* no blend */
}

static uint8_t g_saved[WINDOW];

void wrap_party_draw_orig(Cpu* c);
void wrap_party_draw(Cpu* c) {
    uint32_t o = hero_object();
    if (!o || c->r[1] != hero_index() || mem_read8(WALK_FLAG) != 1 || session_running() || session_hidden()) {
        wrap_party_draw_orig(c);
        return;
    }
    g_field_drawn = 1;
    Cpu in = *c;
    uint8_t* hero = &g_main_ram[o - 0x02000000u];
    memcpy(g_saved, hero, WINDOW);
    for (int g = 0; g < GHOST_MAX; g++) {
        g_plates[g].on = 0;
        if (!g_ghosts[g].on || (gx_read(0x604) & 0xFFFF) > POLY_LIMIT) continue;
        pose_hero(o, &g_ghosts[g].pose);
        g_ghost_free_syncs = SYNCS;
        *c = in;
        wrap_party_draw_orig(c);
        g_ghost_free_syncs = 0;
        memcpy(hero, g_saved, WINDOW);
        g_plates[g] = project(&g_ghosts[g].pose);
    }
    *c = in;
    wrap_party_draw_orig(c);                                    /* the Hero itself, last */
}
