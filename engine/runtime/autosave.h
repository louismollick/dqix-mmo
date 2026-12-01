/* Auto-save (autosave.c): the game's own Quick Save, made silently. */
#pragma once
#include <stdint.h>
#include "cpu.h"

/* transmog.c's wrap_party_frame, the field's frame: a quick save when one is due. */
void autosave_field(Cpu* c, uint32_t field);
/* Once a frame (input.c): notices battles ending. */
void autosave_frame(void);
/* The page: a quick save as soon as the player is free to walk (before a Visit). */
void autosave_request(void);
/* Quick saves written since power-on, and asked-for ones that couldn't be made. */
uint32_t autosave_count(void);
uint32_t autosave_failed(void);
