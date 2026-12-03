/* Ghosts (CONTEXT.md): other players drawn in this game, each in their own
 * look (as copies of the Hero until it is built), and the Hero's own state
 * for the MMO layer to send (ghost.c). */
#pragma once
#include <stdint.h>
#include "cpu.h"

enum { GHOST_MAX = 8, GHOST_LOOK_SIZE = 28, GHOST_NAME_SIZE = 12 };

/* Where a character is and what it is doing, in the game's own units. */
typedef struct {
    int32_t x, y, z;          /* position, fx32 world units (4096 = 1) */
    int32_t facing;           /* rotation about y, fx32 radians (0x6488 = a full turn) */
    int32_t pkg;              /* animation package id (0: the field's stand/run/...) */
    int32_t anim;             /* animation index in that package (0 stand, 1 run) */
    int32_t time;             /* animation time, fx32 frames; the engine wraps it to the animation's length */
    int32_t step;             /* how much the time moves per frame */
} GhostPose;

/* The Hero, as ghost_read_hero() fills it. */
typedef struct {
    int32_t map;              /* the Map id */
    int32_t free;             /* 1 while free to walk (not in a menu, dialogue, battle or cutscene) */
    GhostPose pose;
    uint8_t look[GHOST_LOOK_SIZE];   /* the game's appearance packet (parts, colours, build) */
    char name[GHOST_NAME_SIZE];      /* 0-terminated */
    int32_t vocation, level;
} GhostHero;

/* One slot of the Ghost table. The page writes `on`, `pose` and `look`
 * every frame (look: the player's appearance packet as their GhostHero had
 * it, all zero while not known yet); the engine writes where its nameplate
 * goes in the picture on screen, in pixels of both screens one above the
 * other (256x384, as dqix_screen), and whether it was drawn in its own look
 * (`own`; else as the Hero). */
typedef struct {
    int32_t on;
    GhostPose pose;
    int32_t plate_on, plate_x, plate_y;
    int32_t own;
    uint8_t look[GHOST_LOOK_SIZE];
} Ghost;

extern Ghost g_ghosts[GHOST_MAX];
void ghost_test_page(void);       /* tests: DQIX_GHOSTS_TEST writes the table, where the page does */
int ghost_read_hero(GhostHero* out);   /* 0 when there is no Hero (title screen, loading) */
/* Where the Hero is in the picture on screen (pixels of both screens one above the other, as
 * the plates): on, x, above its head (y), its feet (y). Only read: the page's snapshot of it. */
extern int32_t g_hero_box[4];
int ghost_look_ok(const uint8_t* look);   /* a look from the network is one the game can make (ghost.c) */
extern int g_ghost_free_syncs;         /* > 0 while Ghosts are drawn: those ARM9 syncs cost no DS time (dispatch.c) */
void ghost_swap(void);                 /* the 3D picture was swapped (gpu3d.c) */
void ghost_frame(void);                /* each frame (io.c): no plates while the field isn't drawn */
void ghost_party_frame(Cpu* c, uint32_t field);   /* after the party's frame on the field (transmog.c) */
int ghost_field_building(uint32_t field);          /* a character's model is being built on this field (autosave.c) */
/* Around every ARM9 thread switch and interrupt (threads.c, cpu_bios.c): a
 * Ghost's look lent to the game steps out while other game code runs, and
 * back in after (ghost.c "looks"). */
int ghost_step_out(void);              /* the look it was, or -1 */
void ghost_step_back(int look);
