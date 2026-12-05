/* Ghosts (CONTEXT.md): other players on the same Map, drawn in this game by
 * the game's own character drawing, without becoming part of the game.
 *
 * The MMO layer (the page, through web_export.c) reads the Hero with
 * ghost_read_hero() and sends it to the Map room; it writes everyone else
 * into g_ghosts each frame, and reads back where their nameplates go.
 *
 * The Hero (USA addresses; layouts from the dqix-decomp's Object3D.h, checked
 * in RAM; the Hero's object: dqix_ram.h). A GameObject starts with an Object3D:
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
 *
 * Drawing: func_ov017_0218eafc(field, object index) draws one party member
 * on the field, whole: the body and the parts the game hangs on its bones
 * (face, hair, weapon, shield: Object3Ds next to the GameObject in RAM). It
 * is wrapped (wrap.txt). When the game draws the Hero, each Ghost is drawn
 * first, posed and then put back, and the Hero's real draw comes last, so
 * what the game may read afterwards (bone matrices) is the Hero's. Ghosts get
 * the game's own model, skeleton, animation, lighting and depth testing
 * against the scenery, and add no game object, so nothing in the game can
 * see them.
 *
 * Looks: each Ghost is drawn in its player's own look, built by the game
 * outside the DS's memory (see "looks" below), the nearest first. Until its
 * look is built (or when it can't be) it is drawn as the Hero: the Hero's
 * object and its parts (WINDOW bytes) are saved, the Ghost's pose is written
 * in, the real draw runs, and everything is put back byte for byte.
 *
 * Drawing a Ghost (mostly GXFIFO DMA) must not cost the game DS time, or
 * Ghosts would slow it down, so while one is drawn the ARM9's syncs are free
 * (g_ghost_free_syncs, dispatch.c). They still deliver interrupts: the draw
 * waits on DMA completions. The budget is limited, in case the draw ever
 * waits on time itself.
 *
 * Nameplates: each Ghost's head is projected with the field camera
 * (0x0210A05C, world to camera, 4x3) and the geometry engine's projection,
 * and the page draws the names there. They follow the 3D picture: the
 * positions of the Ghosts drawn into a picture are shown when it is swapped.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nds.h"
#include "gpu3d.h"
#include "session.h"
#include "ghost.h"
#include "dqix_ram.h"

#define CAMERA_MTX  0x0210A05Cu
#define WINDOW      0x2100u           /* the Hero's GameObject and its part objects */
#define SYNCS       512               /* free 512-cycle syncs per Ghost */
#define POLY_LIMIT  1400              /* no more Ghosts past this many polygons (the DS has 2048): leave the Hero and the rest of the scene room */
#define NAME_Y      (int32_t)(1.8 * 4096)   /* the nameplate, above the feet */

_Static_assert(sizeof(GhostPose) == 32 && sizeof(Ghost) == 80 && sizeof(GhostHero) == 88,
               "the page reads and writes these (apps/web/src/game/ghosts.ts)");

Ghost g_ghosts[GHOST_MAX];
int g_ghost_free_syncs;
static int g_log = -1;                /* DQIX_GHOST_LOG=1: what happens to the looks, on stderr */

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22) || is_extra_ram(a); }
/* n bytes of main RAM (or the extra RAM: the Ghosts' looks) at a, or 0 if they aren't all in it. */
static uint8_t* ram(uint32_t a, uint32_t n) {
    if (a >= EXTRA_RAM_BASE && a + n <= EXTRA_RAM_BASE + EXTRA_RAM_SIZE) return &g_extra_ram[a - EXTRA_RAM_BASE];
    return a >= 0x02000000u && a + n <= 0x02000000u + MAIN_RAM_SIZE ? &g_main_ram[a - 0x02000000u] : 0;
}

static uint32_t obj_at(int i) { return mem_read32(GAMESTATE + 8 + 4 * (uint32_t)i); }
static void set_obj(int i, uint32_t o) { mem_write32(GAMESTATE + 8 + 4 * (uint32_t)i, o); }
static uint32_t hero_index(void) { return mem_read32(GAMESTATE + 0x3ACu); }
/* The Hero's GameObject with its model, or 0. */
static uint32_t hero_with_model(void) {
    uint32_t o = hero_object();
    return is_ram(o) && is_ram(mem_read32(o + 8)) && ram(o, WINDOW) ? o : 0;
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
    uint32_t o = hero_with_model(), d = o ? mem_read32(o + 0x150) : 0;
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
typedef struct { int on, x, y, own; } Plate;
static Plate g_plates[GHOST_MAX];     /* the picture being drawn */
static int g_field_drawn;             /* the Hero was drawn on the field since the last swap */
static uint64_t g_field_frame;        /* the frame it was last drawn there */
void gpu3d_get_proj(int32_t out[16]);

/* Where a point above the Ghost's feet lands in the 3D picture (256x192), or
 * off when outside it. ghost_swap then adds the screen the 3D is on, so a
 * point just past the picture's edge must not count: it would land on the
 * other screen (a name drawn over the top screen's party bar). In
 * widescreen (the GPU renderer, gpu3d.c) the picture goes g_wide_side DS
 * pixels past each side: x runs from -side to 256 + side. */
static Plate project_at(const GhostPose* p, int32_t up) {
    int32_t w[3] = { p->x, p->y + up, p->z }, proj[16];
    double v[3], clip[4];
    for (int c = 0; c < 3; c++) {
        v[c] = (int32_t)mem_read32(CAMERA_MTX + 36 + 4 * (uint32_t)c) / 4096.0;
        for (int k = 0; k < 3; k++) v[c] += w[k] / 4096.0 * (int32_t)mem_read32(CAMERA_MTX + 12 * (uint32_t)k + 4 * (uint32_t)c) / 4096.0;
    }
    gpu3d_get_proj(proj);
    for (int c = 0; c < 4; c++) clip[c] = (v[0] * proj[c] + v[1] * proj[4 + c] + v[2] * proj[8 + c] + proj[12 + c]) / 4096.0;
    if (clip[3] <= 0.01) return (Plate){ 0, 0, 0, 0 };
    double x = (clip[0] / clip[3] + 1) * 128, y = (1 - clip[1] / clip[3]) * 96;
    int side = g_wide_side > 0 ? g_wide_side : 0;
    if (x < -side || x >= 256 + side || y < 0 || y >= 192) return (Plate){ 0, 0, 0, 0 };
    return (Plate){ 1, (int)x, (int)y, 0 };
}
static Plate project(const GhostPose* p) { return project_at(p, NAME_Y); }

/* The Hero in the picture being drawn: above its head (as a nameplate) and at
 * its feet. Shown with the picture, as the plates (g_hero_box). */
static Plate g_hero_head, g_hero_feet;
int32_t g_hero_box[4];

/* The picture finished is the one drawn since the last swap. A swap without
 * a field draw in it (the field draws at 30 fps) keeps the last plates
 * (for a few frames: ghost_frame). */
void ghost_swap(void) {
    if (!g_field_drawn && mem_read8(WALK_FLAG) == 1) return;
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    int bottom = !(pow >> 15 & 1);                              /* POWCNT1: the 3D is on the bottom screen (as gpu2d.c) */
    for (int g = 0; g < GHOST_MAX; g++) {
        g_ghosts[g].plate_on = g_plates[g].on; g_ghosts[g].plate_x = g_plates[g].x;
        g_ghosts[g].plate_y = g_plates[g].y + (bottom ? 192 : 0);
        g_ghosts[g].own = g_plates[g].own;
    }
    g_hero_box[0] = g_hero_head.on && g_hero_feet.on;
    g_hero_box[1] = g_hero_feet.x;
    g_hero_box[2] = g_hero_head.y + (bottom ? 192 : 0);
    g_hero_box[3] = g_hero_feet.y + (bottom ? 192 : 0);
    memset(g_plates, 0, sizeof g_plates);
    g_hero_head = g_hero_feet = (Plate){ 0, 0, 0, 0 };
    g_field_drawn = 0;
}

/* Each frame (io.c): once the field hasn't been drawn for a few frames, its
 * plates (and the Hero's box) go. A menu screen of its own (Battle Records)
 * stops drawing the field with the walk flag still 1, and ghost_swap would
 * keep the last plates over it. The field draws every 2 frames. */
void ghost_frame(void) {
    if (g_frame - g_field_frame <= 6) return;
    for (int g = 0; g < GHOST_MAX; g++) g_ghosts[g].plate_on = 0;
    g_hero_box[0] = 0;
}

/* ---------------------------------------------------------------- looks
 * The field keeps 4 character slots (field+0x12C8, 0x5EC bytes each; +0 the
 * character index in it, s16, < 0 when free; +2 the slot's number n), one per
 * party member, reserved when the Map loads. Slot n has a model heap (an SDK
 * frame heap; its SafeAllocator at field+0x38+(n+1)*0x14 holds the heap's
 * header address) and a texture arena (field+0x2CC+(n+1)*0x70: a fixed 16 KB
 * of texture VRAM and 1.5 KB of palette). The game's "put a character on the
 * field", func_ov017_0218f064(field, index, kind, build, [sp] 0), takes the
 * first free slot (func_ov017_021a11b4), resets its heap, makes a follower's
 * GameObject (kind 0x1000) at `index` in the object table and its 11 part
 * objects at 0x13 + 12*index.., points the object's +0x150 at the character
 * record whose id (+0x568) is `index` (4 records of 0x964 bytes at
 * GameState+0x474; the index must be < 4), and queues the model's build: a
 * job in the field's list (field+0x373C, 12 of 0x48 bytes: +2 queued, +8 the
 * index) that func_ov017_021b2fac steps through over 20-60 frames (the part
 * files load on the game's background loader thread, the colours come from
 * the look). Its textures go to VRAM at a later VBlank
 * (StageTexFileImageData, StageTexFilePaletteData).
 *
 * A full party leaves no slot free, so a Ghost's look is built outside the
 * DS's memory: each look has its own heap in extra RAM (nds.h, 112 KB each),
 * and borrows the rest from the game only while the game works on it for us,
 * during the spawn, each step of its build job and each draw: slot 3 (its
 * struct, its heap header's state pointed at the look's own heap, its
 * arena), character index 3 in the object table, and a party record
 * (Lent). Around each of those calls the game's bytes and the look's are
 * swapped, and swapped back after, so between them the game has everything
 * as it was: the HUD, menus, saving, battles and cutscenes see the real
 * party only, and a companion in slot 3 is never touched. The look's
 * textures are written to its own copy instead of VRAM (wrap_stage_image,
 * wrap_stage_palette), and its polygons read them from there (gpu3d.h banks).
 * The game's memory is the same with or without Ghosts, so the Shadow
 * computes the same game.
 *
 * Which: every Ghost's look is built, the nearest first, one at a time,
 * starting while the Hero is free to walk; built looks stay for the field (a
 * new Map or field builds them again), the ones no Ghost wears are given up
 * when a build needs room. A Ghost whose look is the Hero's, or not known yet or not
 * a look the game could make (ghost_look_ok, and not one whose build made no
 * model before: an item id of the right kind that names no item), is drawn
 * as the Hero. Not while playing together (session.c: every console must
 * stay identical).
 *
 * Tried and dropped: hiding the party's followers to free their slots (it
 * breaks battles: the game builds a battle's party from the followers on the
 * field, so the Hero fought alone); the lounge guests' slot (kind 0x4000,
 * heap field+0x1DC: empty outside the Quester's Rest lounge); stepping the
 * build job from here, which hung the game when the Hero left the Map
 * mid-build (the Map's change waits for its loads), so the job stays in the
 * field's list and the game steps it. */
#define SLOTS       0x12C8u
#define SLOT_SIZE   0x5ECu
#define HEAPS       0x38u
#define ARENAS      0x2CCu
#define ARENA_SIZE  0x70u
#define HDR_STATE   0x0Cu             /* a frame heap's header: child list, start, end, attributes, head, tail, saved state */
#define HDR_SIZE    0x24u
#define RECORD(k)   (GAMESTATE + 0x474u + 0x964u * (uint32_t)(k))
#define REC_SIZE    0x964u
#define REC_ID      0x568u
#define REC_NAME    0x3Cu
#define REC_LOOK    0x488u
#define JOBS        0x373Cu
#define JOB_SIZE    0x48u
#define NJOBS       12
#define PARTS(i)    (0x13 + 12 * (i))
#define NPARTS      11
#define LEND        3                 /* the slot and character index a look borrows */
#define LOOKS_MAX   (GHOST_MAX + 1)
#define REGION      0x1C000u          /* each look's heap in extra RAM, and its proxies at the end */
#define PROXIES     24
#define PROXY_SIZE  0x14u             /* a SafeAllocator */
#define TEX_MAX     0x4000u
#define PAL_MAX     0x600u
#define FN_SPAWN    0x0218F064u
#define KIND_FOLLOWER 0x1000u
#define BUILD_GAP   20                /* frames from one build's end to the next's start: frames with no build, when the auto-save can go (autosave.c) */
#define LOADER      0x02104308u       /* BackgroundLoader*: +0x124 its task count, +0x128 its tasks of 0x44 bytes (+0x34 the task's allocator) */
_Static_assert(LOOKS_MAX * REGION <= EXTRA_RAM_SIZE && LOOKS_MAX < GPU3D_BANKS, "a heap and a texture bank per look");

/* What a look borrows from the game (see above): the look's side of it while
 * the game has its own, and the game's while the look's is in. */
typedef struct {
    uint8_t hdr[HDR_SIZE], slot[SLOT_SIZE], arena[ARENA_SIZE], rec[REC_SIZE];
    uint32_t objs[1 + NPARTS];
} Lent;

enum { LOOK_NONE, LOOK_BUILDING, LOOK_READY };
typedef struct {
    int state;
    uint8_t look[GHOST_LOOK_SIZE];
    int rec;                          /* the record it borrows */
    uint32_t obj, job;                /* its GameObject (in its heap) and its build job */
    uint64_t since;
    Lent lent;
    uint8_t tex[TEX_MAX], pal[PAL_MAX];   /* its textures, gpu3d.h bank 1 + its number */
    uint32_t proxied[PROXIES];        /* the lent allocators its proxies stand for (see wrap_queue_file) */
    int nproxies;
} Look;
static Look g_looks[LOOKS_MAX];
static int g_in = -1;                 /* the look in the game now, or -1 */
static uint32_t g_field;              /* the field the looks were built on */
static int g_map = -1;
static uint64_t g_last_build;
static uint8_t g_failed[8][GHOST_LOOK_SIZE];   /* the last looks whose build made no model */
static int g_nfailed;

static const char* say(const uint8_t* look) {
    static char s[2 * GHOST_LOOK_SIZE + 1];
    for (int i = 0; i < GHOST_LOOK_SIZE; i++) snprintf(s + 2 * i, 3, "%02x", look[i]);
    return s;
}

/* Whether a look from the network is one the game can make: every part an
 * item of its own kind (or none where none can be worn), the colours in the
 * game's tables (wiki: Character-Colours: 8 skin tones in bits 1-3 of +0x14,
 * 8 eye colours in bits 4-7, 10 hair colours in the low 4 bits of +0x15) and
 * a sane build. Anything else could make a broken model (an item of the
 * wrong kind makes an invisible one) or read past the game's tables, so it
 * is drawn as the Hero instead. */
int ghost_look_ok(const uint8_t* l) {
    static const struct { int lo, hi, none; } part[10] = {
        { 13000, 13999, 1 }, { 16000, 16999, 1 }, { 9020, 9033, 0 }, { 9000, 9013, 0 }, { 14000, 15999, 1 },
        { 17000, 17999, 1 }, { 12000, 12999, 1 }, { 19000, 20999, 1 }, { 21000, 21999, 1 }, { 18000, 18999, 1 },
    };   /* torso, legs, face, hairstyle, arms, feet, head, weapon, shield, accessory (item ids, as transmog.c) */
    for (int i = 0; i < 10; i++) {
        int id = l[2 * i] | l[2 * i + 1] << 8;
        if (!(id >= part[i].lo && id <= part[i].hi) && !(part[i].none && id == 0xFFFF)) return 0;
    }
    int sleeves = l[0x16] | l[0x17] << 8, w = l[0x18] | l[0x19] << 8, h = l[0x1A] | l[0x1B] << 8;
    return (l[0x14] >> 4) <= 7 && (l[0x15] & 0xF) <= 9 && (sleeves == 0xFFFF || (sleeves >= 14000 && sleeves <= 14999))
        && w >= 0x800 && w <= 0x1800 && h >= 0x800 && h <= 0x1800;   /* 4096 = 1: half to one and a half */
}

static uint32_t slot_at(int n) { return g_field + SLOTS + SLOT_SIZE * (uint32_t)n; }
static int16_t slot_index(uint32_t slot) { return (int16_t)mem_read16(slot); }
static int16_t rec_id(int k) { return (int16_t)mem_read16(RECORD(k) + REC_ID); }

/* A character's model is being built on this field: a build job of it
 * queued, for anyone (autosave.c waits until there is none: a quick save overwrites
 * the part files a build is loading). */
int ghost_field_building(uint32_t field) {
    for (int j = 0; j < NJOBS; j++)
        if (mem_read8(field + JOBS + JOB_SIZE * (uint32_t)j + 2)) return 1;
    return 0;
}
static uint32_t heap_header(void) { return mem_read32(g_field + HEAPS + 0x14u * (LEND + 1)); }
static uint32_t arena_at(void) { return g_field + ARENAS + ARENA_SIZE * (LEND + 1); }
static uint32_t region_of(const Look* L) { return EXTRA_RAM_BASE + REGION * (uint32_t)(L - g_looks); }
static uint32_t proxy_at(const Look* L, int k) { return region_of(L) + REGION - PROXIES * PROXY_SIZE + PROXY_SIZE * (uint32_t)k; }
static int bank_of(const Look* L) { return 1 + (int)(L - g_looks); }

/* The game's bytes and the look's change places (into the game, or back). */
static void swap_bytes(uint8_t* a, uint8_t* b, uint32_t n) {
    uint8_t t[REC_SIZE];
    for (uint32_t o = 0; o < n; o += sizeof t) {
        uint32_t k = n - o < sizeof t ? n - o : (uint32_t)sizeof t;
        memcpy(t, a + o, k); memcpy(a + o, b + o, k); memcpy(b + o, t, k);
    }
}
static void exchange(Look* L) {
    Lent* l = &L->lent;
    swap_bytes(ram(heap_header() + HDR_STATE, HDR_SIZE), l->hdr, HDR_SIZE);
    swap_bytes(ram(slot_at(LEND), SLOT_SIZE), l->slot, SLOT_SIZE);
    swap_bytes(ram(arena_at(), ARENA_SIZE), l->arena, ARENA_SIZE);
    swap_bytes(ram(RECORD(L->rec), REC_SIZE), l->rec, REC_SIZE);
    for (int p = 0; p <= NPARTS; p++) {
        int i = p ? PARTS(LEND) + p - 1 : LEND;
        uint32_t o = obj_at(i); set_obj(i, l->objs[p]); l->objs[p] = o;
    }
}
static void look_in(Look* L) { exchange(L); g_in = (int)(L - g_looks); }
static void look_out(Look* L) { exchange(L); g_in = -1; }
static uint16_t g_taken[LEND];        /* during a spawn: the other slots, marked taken (build) */
static int g_marking;
static void mark(int on) {
    for (int n = 0; n < LEND; n++) mem_write16(slot_at(n), on && (int16_t)g_taken[n] < 0 ? 0x7FFF : g_taken[n]);
}
/* A look is in the game for one call of ours, but that call can block (on a
 * mutex the loader thread holds, on DMA), and other game threads and
 * interrupt handlers then run (the loader thread was seen working inside a
 * look's build steps), and emulated time passes (the frame can end: the page,
 * the journal's fingerprint, the ARM7): they must see the game's own bytes, a
 * companion at index 3 and its slot. So every thread switch, interrupt and
 * passing of time steps the look out (threads.c, cpu_bios.c, dispatch.c),
 * and back in when the code that lent it runs again. */
int ghost_step_out(void) {
    int i = g_in;
    if (i >= 0) { if (g_marking) mark(0); look_out(&g_looks[i]); }
    return i;
}
void ghost_step_back(int i) {
    if (i >= 0) { look_in(&g_looks[i]); if (g_marking) mark(1); }
}

/* What the game needs to work on a look is there (the field could have
 * changed under a build without the Map changing). */
static int can_lend(void) {
    return ram(g_field + SLOTS, 4 * SLOT_SIZE) && ram(g_field + JOBS, NJOBS * JOB_SIZE) && ram(heap_header(), 0x30)
        && mem_read32(heap_header()) == 0x46524D48u;   /* "FRMH": a frame heap */
}

/* (Its texture bank stays: polygons drawn with it may not be rendered yet.) */
static void drop(Look* L, const char* why) {
    if (g_log > 0) fprintf(stderr, "[f%llu] ghost: look %s dropped: %s\n", (unsigned long long)g_frame, say(L->look), why);
    L->state = LOOK_NONE;
}
/* Whether the loader still has a task of this look's (its allocator one of
 * the look's proxies): its files could still land in the look's memory, so a
 * look given up mid-build (a new field) isn't reused until there is none. */
static int region_loading(const Look* L) {
    uint32_t ld = mem_read32(LOADER), n = ram(ld, 0x128) ? mem_read32(ld + 0x124) : 0;
    for (uint32_t t = 0; t < n && t < 64; t++) {
        uint32_t a = mem_read32(ld + 0x128 + 0x44 * t + 0x34);
        if (a >= proxy_at(L, 0) && a < proxy_at(L, PROXIES)) return 1;
    }
    return 0;
}

/* The look whose memory holds a, or 0. */
static Look* look_at(uint32_t a) {
    if (!is_extra_ram(a)) return 0;
    uint32_t i = (a - EXTRA_RAM_BASE) / REGION;
    return i < LOOKS_MAX && g_looks[i].state != LOOK_NONE ? &g_looks[i] : 0;
}

static Look* look_of(const uint8_t* look, int state) {
    for (int i = 0; i < LOOKS_MAX; i++)
        if (g_looks[i].state == state && !memcmp(g_looks[i].look, look, GHOST_LOOK_SIZE)) return &g_looks[i];
    return 0;
}

/* Builds a look in its own heap (see above); 0 if it couldn't start. */
static int build(Cpu* c, Look* L, const uint8_t* look) {
    uint32_t hero = hero_with_model(), hero_rec = hero ? mem_read32(hero + 0x150) : 0;
    int rec = -1;                     /* the record of index 3 (a companion's), else a free one */
    for (int k = 0; k < 4; k++) if (rec_id(k) == LEND) rec = k;
    for (int k = 0; k < 4 && rec < 0; k++) if (rec_id(k) < 0) rec = k;
    if (rec < 0 || !ram(hero_rec, REC_SIZE) || !can_lend()) return 0;
    for (int j = 0; j < NJOBS; j++) {         /* a build of index 3 queued (a companion's): the spawn would take its job (func_ov017_021a4658 finds one by its index) */
        uint32_t job = g_field + JOBS + JOB_SIZE * (uint32_t)j;
        if (mem_read8(job + 2) && (int16_t)mem_read16(job + 8) == LEND) return 0;
    }

    /* The look's side, as a free slot 3 would be: its heap empty, its slot
     * free, the Hero's record with the Ghost's look (and no name: transmog.c
     * tells characters apart by name), nothing at index 3. */
    Lent* l = &L->lent;
    uint32_t hh = heap_header(), start = mem_read32(hh + 0x18), end = mem_read32(hh + 0x1C), size = end - start;
    if (size > REGION - PROXIES * PROXY_SIZE) return 0;
    uint32_t base = region_of(L), st[9] = { 0, 0, mem_read32(hh + 0x14) & 0xFFFF0000u, base, base + size, mem_read32(hh + 0x20), base, base + size, 0 };
    memcpy(l->hdr, st, sizeof st);    /* no children, start, end, attributes, head, tail, no saved state */
    memcpy(l->slot, ram(slot_at(LEND), SLOT_SIZE), SLOT_SIZE);
    l->slot[0] = l->slot[1] = 0xFF;
    memcpy(l->arena, ram(arena_at(), ARENA_SIZE), ARENA_SIZE);
    memcpy(l->rec, ram(hero_rec, REC_SIZE), REC_SIZE);
    memcpy(l->rec + REC_LOOK, look, GHOST_LOOK_SIZE);
    memset(l->rec + REC_NAME, 0, 16);
    l->rec[REC_ID] = LEND; l->rec[REC_ID + 1] = 0;
    memset(l->objs, 0, sizeof l->objs);
    L->rec = rec;
    L->nproxies = 0;
    memcpy(L->look, look, GHOST_LOOK_SIZE);
    memset(L->tex, 0, TEX_MAX); memset(L->pal, 0, PAL_MAX);
    uint32_t ar = arena_at(), tlo = (mem_read32(ar + 80) & 0xFFFF) << 3, tsz = mem_read32(ar + 84);
    uint32_t plo = (mem_read32(ar + 104) & 0xFFFF) << 3, psz = mem_read32(ar + 108);
    g_tex_banks[bank_of(L)] = (TexBank){ tlo, tlo + (tsz < TEX_MAX ? tsz : TEX_MAX), plo, plo + (psz < PAL_MAX ? psz : PAL_MAX), L->tex, L->pal };

    look_in(L);
    for (int n = 0; n < LEND; n++) g_taken[n] = mem_read16(slot_at(n));
    g_marking = 1; mark(1);           /* the spawn takes the first free slot: slot 3 */
    Cpu saved = *c;
    c->r[13] = saved.r[13] - 8; mem_write32(c->r[13], 0);
    c->r[0] = g_field; c->r[1] = LEND; c->r[2] = KIND_FOLLOWER; c->r[3] = 1;
    dispatch_call(c, FN_SPAWN, 0);
    *c = saved;
    mark(0); g_marking = 0;
    uint32_t o = obj_at(LEND), job = 0;
    for (int j = 0; j < NJOBS; j++) {         /* its build job */
        uint32_t jb = g_field + JOBS + JOB_SIZE * (uint32_t)j;
        if (mem_read8(jb + 2) && (int16_t)mem_read16(jb + 8) == LEND) job = jb;
    }
    L->obj = o; L->job = job;
    int made = is_extra_ram(o) && mem_read32(o + 0x150) == RECORD(rec) && mem_read32(o + 0x154) == slot_at(LEND) && slot_index(slot_at(LEND)) == LEND;
    look_out(L);
    if (!made || !job) {
        /* Not made as it should be: whatever it left is the look's, out of the game. Its job, if any,
         * stays queued for an object it won't find (func_ov017_021b2fac ends it); its steps still get
         * the look's side. */
        fprintf(stderr, "ghost: a look's character was made wrong (object %08x, job %08x)\n", o, job);
        if (!job) { L->state = LOOK_NONE; return 0; }
    }
    L->state = LOOK_BUILDING;
    L->since = g_frame;
    if (g_log > 0) fprintf(stderr, "[f%llu] ghost: building look %s: record %d, heap %08x, object %08x, job %08x\n",
                           (unsigned long long)g_frame, say(look), rec, base, o, L->job);
    return 1;
}

/* func_ov017_021b2fac(job): one step of a model's build (wrap.txt), as the
 * field steps its jobs once a frame (during a Map's change too). A look's own
 * steps (its job, for index 3, on its Map) run with its side in the game.
 * (The game finds a character's unfinished job by its index, so a companion's
 * rebuild asked for in the second a look builds, its equipment changed in a
 * menu, would take the look's job: the look is built, and the companion
 * shows its old gear until the next Map.) */
void wrap_model_job_orig(Cpu* c);
void wrap_model_job(Cpu* c) {
    uint32_t job = c->r[0];
    Look* L = 0;
    for (int i = 0; i < LOOKS_MAX && !L; i++)
        if (g_looks[i].state == LOOK_BUILDING && g_looks[i].job == job) L = &g_looks[i];
    if (L && ((int16_t)mem_read16(job + 8) != LEND || mem_read16(PLACE) != g_map || !can_lend())) L = 0;
    if (L) look_in(L);
    wrap_model_job_orig(c);
    if (L) look_out(L);
}

/* The background loader. A look's part files are loaded by the game's
 * background loader thread, into memory it allocates later, between frames,
 * through the allocator it was given (BackgroundLoader::QueueFileTask(name,
 * id, archive, SafeAllocator*)): one of slot 3's, which then holds the game's
 * side. So a look's build gives it a proxy instead, a copy of that allocator
 * in the look's own memory, and the proxy's allocations and frees
 * (SafeAllocator::Allocate, AllocateReversed, Free) run with the look's side
 * in the game, like its build's steps (the loader thread often runs inside
 * another look's step: that look steps out meanwhile). */
static int lent_allocator(uint32_t a) {
    uint32_t s = slot_at(LEND);
    return (a >= s && a < s + SLOT_SIZE) || a == g_field + HEAPS + 0x14u * (LEND + 1);
}
static Look* proxy_owner(uint32_t a) {
    Look* L = look_at(a);
    return L && a >= proxy_at(L, 0) && a < proxy_at(L, PROXIES) ? L : 0;
}
void wrap_queue_file_orig(Cpu* c);
void wrap_queue_file(Cpu* c) {
    uint32_t sp = c->r[13], alloc = mem_read32(sp);
    Look* L = g_in >= 0 ? &g_looks[g_in] : 0;
    if (!L || !lent_allocator(alloc)) { wrap_queue_file_orig(c); return; }
    int k = 0;
    while (k < L->nproxies && L->proxied[k] != alloc) k++;
    if (k == PROXIES) {               /* (a build uses about a dozen) */
        fprintf(stderr, "ghost: look %s: out of proxies\n", say(L->look));
        wrap_queue_file_orig(c);
        return;
    }
    if (k == L->nproxies) L->proxied[L->nproxies++] = alloc;
    uint32_t px = proxy_at(L, k);
    for (uint32_t i = 0; i < PROXY_SIZE; i += 4) mem_write32(px + i, mem_read32(alloc + i));
    mem_write32(sp, px);
    wrap_queue_file_orig(c);
    mem_write32(sp, alloc);
}
#define PROXIED(name) \
    void wrap_##name##_orig(Cpu* c); \
    void wrap_##name(Cpu* c) { \
        Look* P = proxy_owner(c->r[0]), *was = g_in >= 0 ? &g_looks[g_in] : 0; \
        if (P && P != was) { if (was) look_out(was); look_in(P); } \
        wrap_##name##_orig(c); \
        if (P && P != was) { look_out(P); if (was) look_in(was); } \
    }
PROXIED(alloc)
PROXIED(alloc_reversed)
PROXIED(alloc_free)


/* A look's textures and palette. The game queues a model's copy to VRAM,
 * made at the next VBlank: StageTexFileImageData(tex, b) and
 * StageTexFilePaletteData(tex, b) (wrap.txt), `tex` the model's texture
 * block. For a look's (in its own memory) they copy into its bank instead,
 * at once: the block says where it goes (in 8 bytes) and how big it is. The
 * block is marked staged and no copy is queued (-1, as for no block). */
static void bank_copy(Look* L, int pal, uint32_t to, uint32_t from, uint32_t n) {
    const TexBank* b = &g_tex_banks[bank_of(L)];
    uint32_t lo = pal ? b->pal_lo : b->tex_lo, hi = pal ? b->pal_hi : b->tex_hi;
    uint8_t* dst = pal ? L->pal : L->tex;
    for (uint32_t i = 0; i < n; i++)
        if (to + i >= lo && to + i < hi) dst[to + i - lo] = mem_read8(from + i);
    if (n && (to < lo || to + n > hi))
        fprintf(stderr, "ghost: look %s: %s %x+%x past its bank %x-%x\n", say(L->look), pal ? "palette" : "texture", to, n, lo, hi);
}
void wrap_stage_image_orig(Cpu* c);
void wrap_stage_image(Cpu* c) {
    uint32_t t = c->r[0];
    Look* L = look_at(t);
    if (!L) { wrap_stage_image_orig(c); return; }
    mem_write16(t + 0x10, mem_read16(t + 0x10) | 1);
    bank_copy(L, 0, (mem_read32(t + 0x08) & 0xFFFF) << 3, t + mem_read32(t + 0x14), (uint32_t)mem_read16(t + 0x0C) << 3);
    c->r[0] = 0xFFFFFFFFu;
}
void wrap_stage_palette_orig(Cpu* c);
void wrap_stage_palette(Cpu* c) {
    uint32_t t = c->r[0];
    Look* L = look_at(t);
    if (!L) { wrap_stage_palette_orig(c); return; }
    mem_write16(t + 0x32, mem_read16(t + 0x32) | 1);
    bank_copy(L, 1, (mem_read32(t + 0x2C) & 0xFFFF) << 3, t + mem_read32(t + 0x38), (uint32_t)mem_read16(t + 0x30) << 3);
    c->r[0] = 0xFFFFFFFFu;
}

/* Tests: DQIX_GHOSTS_TEST="dx,dz,look[,from[,to]];..." puts Ghosts beside
 * the Hero, as the page would (where it would: frontend_none.c, once a
 * frame after the page's hook): Ghost g stands dx, dz units from the Hero,
 * posed as the Hero is, in the look (56 hex digits, as GhostHero has it;
 * "-": none known), from frame `from` (0) to `to` (forever). */
void ghost_test_page(void) {
    static int n = -1;
    static struct { double dx, dz; uint8_t look[GHOST_LOOK_SIZE]; unsigned long long from, to; } t[GHOST_MAX];
    if (n < 0) {
        n = 0;
        for (const char* e = getenv("DQIX_GHOSTS_TEST"); e && *e && n < GHOST_MAX; n++) {
            char hex[64] = "";
            t[n].from = 0; t[n].to = ~0ull;
            if (sscanf(e, "%lf,%lf,%63[^,;],%llu,%llu", &t[n].dx, &t[n].dz, hex, &t[n].from, &t[n].to) < 3) break;
            for (int i = 0; i < GHOST_LOOK_SIZE; i++) { unsigned v = 0; if (hex[0] != '-') sscanf(hex + 2 * i, "%2x", &v); t[n].look[i] = (uint8_t)v; }
            e = strchr(e, ';'); if (!e) { n++; break; } e++;
        }
    }
    GhostHero h;
    if (!n || !ghost_read_hero(&h)) return;
    for (int g = 0; g < n; g++) {
        g_ghosts[g].on = g_frame >= t[g].from && g_frame < t[g].to;
        g_ghosts[g].pose = h.pose;
        g_ghosts[g].pose.x += (int32_t)(t[g].dx * 4096); g_ghosts[g].pose.z += (int32_t)(t[g].dz * 4096);
        memcpy(g_ghosts[g].look, t[g].look, GHOST_LOOK_SIZE);
    }
}

static int32_t distance(const GhostPose* a, const GhostPose* b) {
    double d = hypot((double)a->x - b->x, (double)a->z - b->z);
    return d > 0x7FFFFFFF ? 0x7FFFFFFF : (int32_t)d;
}

/* After the party's frame on the field (transmog.c's wrap_party_frame):
 * notes the looks built, and builds the next one wanted. */
void ghost_party_frame(Cpu* c, uint32_t field) {
    if (g_log < 0) { const char* e = getenv("DQIX_GHOST_LOG"); g_log = e ? atoi(e) : 0; }
    int map = mem_read16(PLACE);
    if (field != g_field || map != g_map) {
        for (int i = 0; i < LOOKS_MAX; i++) if (g_looks[i].state) drop(&g_looks[i], "a new field");
        g_field = field; g_map = map;
    }
    if (!can_lend()) return;
    for (int i = 0; i < LOOKS_MAX; i++) {
        Look* L = &g_looks[i];
        uint32_t job = L->job;
        if (L->state != LOOK_BUILDING) continue;
        if (mem_read8(job + 2) && (int16_t)mem_read16(job + 8) == LEND) continue;   /* still building */
        if (!is_extra_ram(mem_read32(L->obj + 8))) {           /* no Model3D */
            memcpy(g_failed[g_nfailed++ % 8], L->look, GHOST_LOOK_SIZE);
            drop(L, "its build made no model");
            g_last_build = g_frame;
            continue;
        }
        L->state = LOOK_READY;
        g_last_build = g_frame;
        if (g_log > 0) fprintf(stderr, "[f%llu] ghost: look %s built in %llu frames\n", (unsigned long long)g_frame, say(L->look), (unsigned long long)(g_frame - L->since));
    }
    GhostHero hero;
    if (!ghost_read_hero(&hero) || !hero.free || session_running() || session_hidden()) return;
    for (int i = 0; i < LOOKS_MAX; i++) if (g_looks[i].state == LOOK_BUILDING) return;   /* one at a time */
    if (g_frame - g_last_build < BUILD_GAP) return;

    /* The nearest Ghost whose look isn't built yet. */
    const uint8_t* want = 0;
    int32_t best = 0x7FFFFFFF;
    for (int g = 0; g < GHOST_MAX; g++) {
        const Ghost* G = &g_ghosts[g];
        int failed = 0;
        for (int f = 0; f < 8; f++) failed |= !memcmp(g_failed[f], G->look, GHOST_LOOK_SIZE);
        if (!G->on || failed || !ghost_look_ok(G->look) || !memcmp(G->look, hero.look, GHOST_LOOK_SIZE) || look_of(G->look, LOOK_READY)) continue;
        int32_t d = distance(&G->pose, &hero.pose);
        if (d < best) { best = d; want = G->look; }
    }
    if (!want) return;
    /* Room: a free look, else one no Ghost wears now. */
    Look* L = 0;
    for (int i = 0; i < LOOKS_MAX && !L; i++) if (!g_looks[i].state && !region_loading(&g_looks[i])) L = &g_looks[i];
    for (int i = 0; i < LOOKS_MAX && !L; i++) {
        if (g_looks[i].state != LOOK_READY) continue;
        int worn = 0;
        for (int g = 0; g < GHOST_MAX; g++) worn |= g_ghosts[g].on && !memcmp(g_ghosts[g].look, g_looks[i].look, GHOST_LOOK_SIZE);
        if (!worn) { drop(&g_looks[i], "no Ghost wears it"); L = &g_looks[i]; }
    }
    if (!L) return;
    g_last_build = g_frame;
    build(c, L, want);
}

/* ---------------------------------------------------------------- drawing */
/* Writes a Ghost's pose into an object. Its animation is looked up in the
 * package the object has now; one it doesn't have stands instead. */
static void pose(uint32_t o, const GhostPose* p) {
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
    uint32_t o = hero_with_model();
    if (!o || c->r[1] != hero_index() || mem_read8(WALK_FLAG) != 1 || session_running() || session_hidden()) {
        wrap_party_draw_orig(c);
        return;
    }
    g_field_drawn = 1;
    g_field_frame = g_frame;
    Cpu in = *c;
    uint8_t* hero = ram(o, WINDOW);
    memcpy(g_saved, hero, WINDOW);
    int lend = in.r[0] == g_field && can_lend();
    for (int g = 0; g < GHOST_MAX; g++) {
        g_plates[g] = (Plate){ 0, 0, 0, 0 };
        if (!g_ghosts[g].on || (gx_read(0x604) & 0xFFFF) > POLY_LIMIT) continue;
        Look* L = lend ? look_of(g_ghosts[g].look, LOOK_READY) : 0;
        *c = in;
        g_ghost_free_syncs = SYNCS;
        if (L) {                                                /* in its own look */
            look_in(L);
            pose(L->obj, &g_ghosts[g].pose);
            c->r[1] = LEND;
            g_gx_bank = bank_of(L);
            wrap_party_draw_orig(c);
            g_gx_bank = 0;
            look_out(L);
        } else {                                                /* as the Hero */
            pose(o, &g_ghosts[g].pose);
            wrap_party_draw_orig(c);
            memcpy(hero, g_saved, WINDOW);
        }
        g_ghost_free_syncs = 0;
        g_plates[g] = project(&g_ghosts[g].pose);
        g_plates[g].own = L != 0;
    }
    *c = in;
    GhostPose me = { .x = (int32_t)mem_read32(o + 0x44), .y = (int32_t)mem_read32(o + 0x48), .z = (int32_t)mem_read32(o + 0x4C) };
    g_hero_head = project(&me);
    g_hero_feet = project_at(&me, 0);
    wrap_party_draw_orig(c);                                    /* the Hero itself, last */
}
