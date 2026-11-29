/* Boot skip (bootskip.c): DQIX_BOOTSKIP=1 runs power-on to the title's
 * Continue unseen, as fast as the frontend goes. */
#pragma once
#include <stdint.h>

/* 1 from power-on until the title's menu (Continue) is up: the frontend
 * then neither paces nor shows frames. */
int bootskip_active(void);

/* input.c, every frame: while active, the taps that get past the title
 * picture ("Begin your adventure"). */
void bootskip_input(int* touch, int* x, int* y);
