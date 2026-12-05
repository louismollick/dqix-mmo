/* DQIX_OUTHASH=file (tests only: engine/tests/same/run.sh): a fingerprint of
 * every frame's picture and of what the GPU renderer reads to draw it, and of
 * main RAM every 120 frames, so two builds can be shown to play the same game.
 * Off (one branch a frame) without the variable. */
#pragma once
#include "gpu3d.h"

/* At the end of every frame's 2D (gpu_frame_done, after HD text's tx_frame_done). */
void outhash_frame(void);
/* Each 3D frame handed to a GPU renderer (DQIX_NO3D's, frontend_none.c): in
 * the next outhash_frame's line. */
void outhash_3d(const Frame3D* f);
