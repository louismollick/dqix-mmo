/* The name's keyboard typed on the PC's keyboard (name_keys.c). */
#pragma once
#include <stdint.h>

/* Once a frame: creating, a character's creation shows (overlay 21); px, the
 * touch screen's picture (256x192, 0xRRGGBB). 1 while its name's keyboard shows. */
int  name_keys_frame(int creating, const uint32_t* px);
/* A character typed: a Unicode code point, '\b' the arrow back, '\n' OK (kept only while the keyboard shows). */
void name_keys_type(uint32_t c);
/* The game's key being pressed for it now: 1 and where on the touch screen, or 0. */
int  name_keys_touch(int* x, int* y);
