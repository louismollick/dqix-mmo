/* The journal: everything from outside the game that changes what it
 * computes, frame by frame, so another copy of the game (the server's
 * shadow, apps/shadow) can run the same session and check it. See journal.c. */
#pragma once
#include <stdint.h>

/* Recording (the player's game, DQIX_JOURNAL=1, or DQIX_JOURNAL_OUT=file natively). */
int journal_recording(void);
void journal_quick_save(void);                     /* autosave_request() was asked for */
void journal_canvass_inject(const uint8_t* card);  /* a guest card went into canvass_inject() */
/* Takes what was recorded since the last call (ending with "complete
 * through frame N"): its length; the bytes are at journal_taken() until the next call. */
uint32_t journal_take(void);
const uint8_t* journal_taken(void);

/* Replaying (the shadow, DQIX_JOURNAL_IN=file or - for stdin). */
int journal_replaying(void);
/* The shadow's fast mode (DQIX_SHADOW=1): no picture or sound is made, only
 * what the game itself computes (gpu2d.c, gpu3d.c, sound.c, main.c, dispatch.c). */
int shadow_mode(void);
/* A skipped scene (the page, dqix_set_unseen): the game runs as the shadow does,
 * no picture or sound, but for one frame in `g_unseen` (0: off), drawn so the
 * page can show it and read the screen. unseen_frame(): this frame isn't drawn. */
extern int g_unseen;
int unseen_frame(void);
/* Nothing to draw this frame: the shadow, or an unseen frame. */
int quiet_frame(void);

/* Both, at fixed points of every frame (the same in every copy): after the
 * page's hook in frontend_frame(), and at the end of input_update() with the
 * frame's buttons and touch (replaying: they are replaced by the journal's). */
void journal_after_page(void);
void journal_inputs(uint16_t* keys, int* touch, int* x, int* y);
