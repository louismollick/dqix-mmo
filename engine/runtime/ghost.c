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
 * first, posed and then put back, and the Hero's real draw comes last, so
 * what the game may read afterwards (bone matrices) is the Hero's. Ghosts get
 * the game's own model, skeleton, animation, lighting and depth testing
 * against the scenery, and add no game object, so nothing in the game can
 * see them.
 *
 * Looks: a Ghost is drawn in its player's own look when the field has room
 * for another character model (see "looks" below: up to 3, the nearest
 * first), else as the Hero: the Hero's object and its parts (WINDOW bytes)
 * are saved, the Ghost's pose is written in, the real draw runs, and
 * everything is put back byte for byte.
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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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

_Static_assert(sizeof(GhostPose) == 32 && sizeof(Ghost) == 80 && sizeof(GhostHero) == 88,
               "the page reads and writes these (apps/web/src/game/ghosts.ts)");

Ghost g_ghosts[GHOST_MAX];
int g_ghost_free_syncs;
static int g_log = -1;                /* DQIX_GHOST_LOG=1: what happens to the looks, on stderr */

static int is_ram(uint32_t a) { return (a >> 22) == (0x02000000u >> 22); }
/* n bytes of main RAM at a, or 0 if they aren't all in it. */
static uint8_t* ram(uint32_t a, uint32_t n) {
    return a >= 0x02000000u && a + n <= 0x02000000u + MAIN_RAM_SIZE ? &g_main_ram[a - 0x02000000u] : 0;
}

static uint32_t obj_at(int i) { return mem_read32(GAMESTATE + 8 + 4 * (uint32_t)i); }
static void set_obj(int i, uint32_t o) { mem_write32(GAMESTATE + 8 + 4 * (uint32_t)i, o); }
static uint32_t hero_index(void) { return mem_read32(GAMESTATE + 0x3ACu); }
/* The Hero's GameObject with its model, or 0. */
static uint32_t hero_object(void) {
    uint32_t i = hero_index();
    uint32_t o = i < 0xE9 ? obj_at((int)i) : 0;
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
typedef struct { int on, x, y, own; } Plate;
static Plate g_plates[GHOST_MAX];     /* the picture being drawn */
static int g_field_drawn;             /* the Hero was drawn on the field since the last swap */
void gpu3d_get_proj(int32_t out[16]);

/* Where a point above the Ghost's feet lands in the 3D picture (256x192), or
 * off when outside it. ghost_swap then adds the screen the 3D is on, so a
 * point just past the picture's edge must not count: it would land on the
 * other screen (a name drawn over the top screen's party bar). In
 * widescreen (the GPU renderer, gpu3d.c) the picture goes g_wide_side DS
 * pixels past each side: x runs from -side to 256 + side. */
extern int g_wide_side;
static Plate project(const GhostPose* p) {
    int32_t w[3] = { p->x, p->y + NAME_Y, p->z }, proj[16];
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

/* The picture finished is the one drawn since the last swap. A swap without
 * a field draw in it (the field draws at 30 fps) keeps the last plates. */
void ghost_swap(void) {
    if (!g_field_drawn && mem_read8(WALK_FLAG) == 1) return;
    uint16_t pow; memcpy(&pow, &g_io[0x304], 2);
    int bottom = !(pow >> 15 & 1);                              /* POWCNT1: the 3D is on the bottom screen (as gpu2d.c) */
    for (int g = 0; g < GHOST_MAX; g++) {
        g_ghosts[g].plate_on = g_plates[g].on; g_ghosts[g].plate_x = g_plates[g].x;
        g_ghosts[g].plate_y = g_plates[g].y + (bottom ? 192 : 0);
        g_ghosts[g].own = g_plates[g].own;
    }
    memset(g_plates, 0, sizeof g_plates);
    g_field_drawn = 0;
}

/* ---------------------------------------------------------------- looks
 * The field keeps 4 character slots (field+0x12C8, 0x5EC bytes each; +0 the
 * character index in it, s16, < 0 when free; +2 the slot's number), one per
 * party member, each with its own model heap and texture arena, reserved
 * when the Map loads whatever the party's size. A Ghost's look is built in a
 * slot the party leaves free, by the game's own "put a character on the
 * field", func_ov017_0218f064(field, index, kind, build, [sp] 0): it takes
 * the first free slot (func_ov017_021a11b4), makes a follower's GameObject
 * (kind 0x1000) at `index` in the object table and its 11 part objects at
 * 0x13 + 12*index.., points the object's +0x150 at the character record
 * whose id (+0x568) is `index` (4 records of 0x964 bytes at GameState+0x474;
 * the index must be < 4), and queues the model's build: a job in the field's
 * list (field+0x373C, 12 of 0x48 bytes: +2 queued, +8 the index) that
 * func_ov017_021b2fac steps through over a few dozen frames (the part files
 * load, the colours come from the look). So a Ghost's look is made by
 * filling a free record with a copy of the Hero's carrying the Ghost's look
 * and spawning a free index (1..3).
 *
 * A build takes 20-60 frames. If the game took the slot back in the middle of
 * one (a battle starting within that time), the part files still loading
 * could land in its new allocations: builds start only while the Hero is
 * free to walk, which keeps that window short, but it isn't closed.
 *
 * Out of the game: the game must never see a Ghost, so it is in the game's
 * tables only while the game works on it for us, during the spawn, each step
 * of its build job (wrap_model_job) and its draw. Between those, its object
 * and parts are out of the object table, its record holds again what the
 * game had there, and its slot says free (index -1): the HUD, menus, saving,
 * battles and cutscenes see the real party only, and the game may take the
 * slot back whenever it wants. Before each use it is checked that the game
 * hasn't (still_ours); if it has, the Ghost goes back to the Hero's look.
 * A look is also given up whenever the Hero isn't free to walk (battles,
 * cutscenes, menus, saving), on a new Map or field, and while playing
 * together (session.c: every console must stay identical).
 *
 * Which: the nearest Ghosts get the free slots (up to 3, 4 minus the party's
 * size: none with a full party. Hiding the Hero's followers on shared Maps
 * would free their slots, but they are the real party, which the HUD, menus
 * and battles use, so that is left for later). One build at a time; a Ghost with a look takes BIAS less distance,
 * so two at about the same distance don't take a slot from each other in
 * turn. A Ghost whose look is the Hero's, or not known yet or not a look the
 * game could make (ghost_look_ok, and not one whose build made no model before:
 * an item id of the right kind that names no item), is drawn as the Hero. */
#define SLOTS       0x12C8u
#define SLOT_SIZE   0x5ECu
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
#define LOOKS_MAX   3
#define FN_SPAWN    0x0218F064u
#define KIND_FOLLOWER 0x1000u
#define BUILD_GAP   20                /* frames from one build's end to the next's start */
#define BIAS        (2 * 4096)        /* see "Which" */

enum { LOOK_NONE, LOOK_BUILDING, LOOK_READY };
typedef struct {
    int state;
    int idx, rec;                     /* its character index (1..3) and record (0..3) */
    uint32_t slot, obj;
    uint32_t parts[NPARTS];
    uint8_t look[GHOST_LOOK_SIZE];
    uint8_t mine[REC_SIZE];           /* the Ghost's record while out of the game */
    uint8_t theirs[REC_SIZE];         /* the game's, while the Ghost's is in */
    uint8_t slot_left[SLOT_SIZE];     /* the slot as the build left it */
    uint64_t since;
} Look;
static Look g_looks[LOOKS_MAX];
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

/* A build job of the field still queued for this index. */
static int job_queued(int idx) {
    for (int j = 0; j < NJOBS; j++) {
        uint32_t job = g_field + JOBS + JOB_SIZE * (uint32_t)j;
        if (mem_read8(job + 2) && (int16_t)mem_read16(job + 8) == idx) return 1;
    }
    return 0;
}

/* Into the game, for the time of one call; out again (the game's view as before). */
static void look_in(Look* L) {
    uint8_t* r = ram(RECORD(L->rec), REC_SIZE);
    memcpy(L->theirs, r, REC_SIZE); memcpy(r, L->mine, REC_SIZE);
    mem_write16(L->slot, (uint16_t)L->idx);
    set_obj(L->idx, L->obj);
    for (int p = 0; p < NPARTS; p++) set_obj(PARTS(L->idx) + p, L->parts[p]);
}
static void look_out(Look* L) {
    uint8_t* r = ram(RECORD(L->rec), REC_SIZE);
    memcpy(L->mine, r, REC_SIZE); memcpy(r, L->theirs, REC_SIZE);
    mem_write16(L->slot, 0xFFFF);
    set_obj(L->idx, 0);
    for (int p = 0; p < NPARTS; p++) set_obj(PARTS(L->idx) + p, 0);
}

/* The game hasn't taken back anything of this Ghost's while it was out:
 * its index, its parts' places, its record, its slot (as the build left it,
 * once built: a battle uses a field slot without marking it taken). */
static int still_ours(const Look* L) {
    if (obj_at(L->idx) || rec_id(L->rec) >= 0 || slot_index(L->slot) >= 0) return 0;
    for (int p = 0; p < NPARTS; p++) if (obj_at(PARTS(L->idx) + p)) return 0;
    return L->state != LOOK_READY || !memcmp(ram(L->slot, SLOT_SIZE), L->slot_left, SLOT_SIZE);
}

/* Given up: nothing to undo, it is out of the game already. A build still
 * queued finds no object at its index and ends (func_ov017_021b2fac). */
static void drop(Look* L, const char* why) {
    if (g_log > 0) fprintf(stderr, "[f%llu] ghost: look %s (index %d) dropped: %s\n", (unsigned long long)g_frame, say(L->look), L->idx, why);
    L->state = LOOK_NONE;
}

static Look* look_of(const uint8_t* look, int state) {
    for (int i = 0; i < LOOKS_MAX; i++)
        if (g_looks[i].state == state && !memcmp(g_looks[i].look, look, GHOST_LOOK_SIZE)) return &g_looks[i];
    return 0;
}

/* Builds a look in a free slot (see above), or returns 0. */
static int build(Cpu* c, Look* L, const uint8_t* look) {
    int idx = 0, rec = -1, free = 0;
    for (int i = 1; i < 4 && !idx; i++) {
        int used = obj_at(i) != 0;
        for (int p = 0; p < NPARTS; p++) used |= obj_at(PARTS(i) + p) != 0;
        for (int k = 0; k < 4; k++) used |= rec_id(k) == i;
        for (int l = 0; l < LOOKS_MAX; l++) used |= g_looks[l].state && g_looks[l].idx == i;
        if (!used) idx = i;
    }
    for (int k = 0; k < 4 && rec < 0; k++) {
        int used = rec_id(k) >= 0;
        for (int l = 0; l < LOOKS_MAX; l++) used |= g_looks[l].state && g_looks[l].rec == k;
        if (!used) rec = k;
    }
    for (int n = 0; n < 4; n++) {
        int used = slot_index(slot_at(n)) >= 0;
        for (int l = 0; l < LOOKS_MAX; l++) used |= g_looks[l].state && g_looks[l].slot == slot_at(n);
        free += !used;
    }
    uint32_t hero = hero_object(), hero_rec = hero ? mem_read32(hero + 0x150) : 0;
    uint8_t* r = ram(RECORD(rec < 0 ? 0 : rec), REC_SIZE);
    if (!idx || rec < 0 || !free || !ram(hero_rec, REC_SIZE)) return 0;

    /* The record: the Hero's with the Ghost's look, and no name (transmog.c
     * tells characters apart by name). */
    memcpy(L->theirs, r, REC_SIZE);
    memcpy(r, ram(hero_rec, REC_SIZE), REC_SIZE);
    memcpy(r + REC_LOOK, look, GHOST_LOOK_SIZE);
    memset(r + REC_NAME, 0, 16);
    mem_write16(RECORD(rec) + REC_ID, (uint16_t)idx);
    /* The other Ghosts' slots look free to the game: it would take the first. */
    for (int l = 0; l < LOOKS_MAX; l++) if (g_looks[l].state) mem_write16(g_looks[l].slot, (uint16_t)g_looks[l].idx);
    Cpu saved = *c;
    c->r[13] = saved.r[13] - 8; mem_write32(c->r[13], 0);
    c->r[0] = g_field; c->r[1] = (uint32_t)idx; c->r[2] = KIND_FOLLOWER; c->r[3] = 1;
    dispatch_call(c, FN_SPAWN, 0);
    *c = saved;
    for (int l = 0; l < LOOKS_MAX; l++) if (g_looks[l].state) mem_write16(g_looks[l].slot, 0xFFFF);

    uint32_t o = obj_at(idx);
    L->idx = idx; L->rec = rec; L->obj = o;
    L->slot = is_ram(o) ? mem_read32(o + 0x154) : 0;
    if (!is_ram(o) || mem_read32(o + 0x150) != RECORD(rec) || !ram(L->slot, SLOT_SIZE) || slot_index(L->slot) != idx) {
        /* not made (no room after all): put back what the game had */
        memcpy(r, L->theirs, REC_SIZE);
        if (is_ram(o)) fprintf(stderr, "ghost: a look's character was made wrong (index %d), left to the game\n", idx);
        return 0;
    }
    for (int p = 0; p < NPARTS; p++) L->parts[p] = obj_at(PARTS(idx) + p);
    memcpy(L->look, look, GHOST_LOOK_SIZE);
    memcpy(L->mine, r, REC_SIZE);                               /* look_out keeps what the game made of it */
    look_out(L);
    L->state = LOOK_BUILDING;
    L->since = g_frame;
    if (g_log > 0) fprintf(stderr, "[f%llu] ghost: building look %s: index %d, record %d, slot %08x, object %08x\n",
                           (unsigned long long)g_frame, say(look), idx, rec, L->slot, o);
    return 1;
}

/* func_ov017_021b2fac(job): one step of a model's build (wrap.txt). A
 * Ghost's character is in the game for the time of its own steps. */
void wrap_model_job_orig(Cpu* c);
void wrap_model_job(Cpu* c) {
    int idx = (int16_t)mem_read16(c->r[0] + 8);
    Look* L = 0;
    for (int i = 0; i < LOOKS_MAX; i++)
        if (g_looks[i].state == LOOK_BUILDING && g_looks[i].idx == idx && g_field) L = &g_looks[i];
    if (L && !still_ours(L)) { drop(L, "the game took its place while it was being built"); L = 0; }
    if (L) look_in(L);
    wrap_model_job_orig(c);
    if (L) look_out(L);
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
 * gives up the looks that can't stay, and builds the next one wanted. */
void ghost_party_frame(Cpu* c, uint32_t field) {
    if (g_log < 0) { const char* e = getenv("DQIX_GHOST_LOG"); g_log = e ? atoi(e) : 0; }
    int map = mem_read16(PLACE);
    if (field != g_field || map != g_map) {
        for (int i = 0; i < LOOKS_MAX; i++) if (g_looks[i].state) drop(&g_looks[i], "a new field");
        g_field = field; g_map = map;
    }
    if (!ram(field + SLOTS, 4 * SLOT_SIZE) || !ram(field + JOBS, NJOBS * JOB_SIZE)) { g_field = 0; return; }
    GhostHero hero;
    int free_to_walk = ghost_read_hero(&hero) && hero.free && !session_running() && !session_hidden();
    for (int i = 0; i < LOOKS_MAX; i++) {
        Look* L = &g_looks[i];
        if (!L->state) continue;
        if (!still_ours(L)) drop(L, "the game took its place");
        else if (L->state == LOOK_BUILDING && !job_queued(L->idx) && g_frame > L->since) {
            g_last_build = g_frame;       /* BUILD_GAP from its end: frames with no build, when the auto-save can go */
            if (!is_ram(mem_read32(L->obj + 8))) {
                memcpy(g_failed[g_nfailed++ % 8], L->look, GHOST_LOOK_SIZE);
                drop(L, "its build made no model");
                continue;
            }
            memcpy(L->slot_left, ram(L->slot, SLOT_SIZE), SLOT_SIZE);
            L->state = LOOK_READY;
            if (g_log > 0) fprintf(stderr, "[f%llu] ghost: look %s built in %llu frames\n", (unsigned long long)g_frame, say(L->look), (unsigned long long)(g_frame - L->since));
        }
        else if (L->state == LOOK_READY && !free_to_walk) drop(L, "the Hero isn't free to walk");
    }
    if (!free_to_walk) return;

    /* The looks wanted: the nearest Ghosts' (one each), as many as there are slots. */
    int room = 0;
    for (int n = 0; n < 4; n++) room += slot_index(slot_at(n)) < 0;  /* (the Ghosts' slots say free too) */
    if (room > LOOKS_MAX) room = LOOKS_MAX;
    int order[GHOST_MAX], n = 0;
    int32_t dist[GHOST_MAX];
    for (int g = 0; g < GHOST_MAX; g++) {
        const Ghost* G = &g_ghosts[g];
        int failed = 0;
        for (int f = 0; f < 8; f++) failed |= !memcmp(g_failed[f], G->look, GHOST_LOOK_SIZE);
        if (!G->on || failed || !ghost_look_ok(G->look) || !memcmp(G->look, hero.look, GHOST_LOOK_SIZE)) continue;
        int dup = 0;
        for (int k = 0; k < n; k++) dup |= !memcmp(g_ghosts[order[k]].look, G->look, GHOST_LOOK_SIZE);
        int32_t d = distance(&G->pose, &hero.pose);
        if (look_of(G->look, LOOK_READY) || look_of(G->look, LOOK_BUILDING)) d = d > BIAS ? d - BIAS : 0;
        if (dup) {                                              /* the same look twice: the nearer counts */
            for (int k = 0; k < n; k++) if (!memcmp(g_ghosts[order[k]].look, G->look, GHOST_LOOK_SIZE) && d < dist[k]) dist[k] = d;
            continue;
        }
        int k = n++;
        for (; k > 0 && dist[k - 1] > d; k--) { order[k] = order[k - 1]; dist[k] = dist[k - 1]; }
        order[k] = g; dist[k] = d;
    }
    if (n > room) n = room;
    /* Ready looks no Ghost wants any more go; building ones finish first. */
    for (int i = 0; i < LOOKS_MAX; i++) {
        Look* L = &g_looks[i];
        int wanted = 0;
        for (int k = 0; k < n; k++) wanted |= !memcmp(g_ghosts[order[k]].look, L->look, GHOST_LOOK_SIZE);
        if (L->state == LOOK_READY && !wanted) drop(L, "no Ghost near wants it");
    }
    for (int i = 0; i < LOOKS_MAX; i++) if (g_looks[i].state == LOOK_BUILDING) return;   /* one at a time */
    if (g_frame - g_last_build < BUILD_GAP) return;
    for (int k = 0; k < n; k++) {
        const uint8_t* look = g_ghosts[order[k]].look;
        if (look_of(look, LOOK_READY)) continue;
        Look* L = 0;
        for (int i = 0; i < LOOKS_MAX && !L; i++) if (!g_looks[i].state) L = &g_looks[i];
        if (L) { g_last_build = g_frame; build(c, L, look); }
        return;
    }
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
    uint32_t o = hero_object();
    if (!o || c->r[1] != hero_index() || mem_read8(WALK_FLAG) != 1 || session_running() || session_hidden()) {
        wrap_party_draw_orig(c);
        return;
    }
    g_field_drawn = 1;
    Cpu in = *c;
    uint8_t* hero = ram(o, WINDOW);
    memcpy(g_saved, hero, WINDOW);
    for (int g = 0; g < GHOST_MAX; g++) {
        g_plates[g] = (Plate){ 0, 0, 0, 0 };
        if (!g_ghosts[g].on || (gx_read(0x604) & 0xFFFF) > POLY_LIMIT) continue;
        Look* L = in.r[0] == g_field ? look_of(g_ghosts[g].look, LOOK_READY) : 0;
        if (L && !still_ours(L)) { drop(L, "the game took its place"); L = 0; }
        *c = in;
        g_ghost_free_syncs = SYNCS;
        if (L) {                                                /* in its own look */
            look_in(L);
            pose(L->obj, &g_ghosts[g].pose);
            c->r[1] = (uint32_t)L->idx;
            wrap_party_draw_orig(c);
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
    wrap_party_draw_orig(c);                                    /* the Hero itself, last */
}
