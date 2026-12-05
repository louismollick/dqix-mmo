/* The name's keyboard (a new character's name, on the touch screen): letters
 * typed on the PC's keyboard press the game's own keys, as the stylus would,
 * so the game does the rest (its 8 letters at most, its own checks). The keys'
 * places and the way pages and Shift are read from the picture are the Modern
 * fork's (recompsmith/Dragon-Quest-IX-Modern frontend_sdl.c: type_key_for,
 * name_typing_step; Copyright (C) 2026 recompsmith, TitanFr199; GPL-3.0).
 *
 * The keyboard's pages, in touch screen pixels: the letters (a..z, or A..Z
 * after Shift (one letter) or Caps (until pressed again)), the accents and
 * the signs. Which one shows is read from the picture before each press.
 *
 * name_keys_frame() once a frame (with the touch screen's picture): 1 while
 * the keyboard shows; name_keys_touch() then gives the key being pressed. */
#include <stdint.h>
#include <string.h>
#include "name_keys.h"

static uint32_t g_q[64];                                          /* typed, not yet pressed */
static int g_n, g_tap_x, g_tap_y, g_tap_frames, g_tap_wait, g_tries, g_on;

void name_keys_type(uint32_t c) { if (g_on && g_n < 64) g_q[g_n++] = c; }

typedef struct { int page, upper, x, y; } Key;                    /* page 0 the letters, 1 the accents, 2 the signs; upper: 1 A..Z, 0 a..z, -1 either */
static int key_for(uint32_t c, Key* k) {
    static const uint32_t row0[] = { '1','2','3','4','5','6','7','8','9','0','-','=' };
    static const uint32_t r1[] = { 'q','w','e','r','t','y','u','i','o','p','[',']' }, r2[] = { 'a','s','d','f','g','h','j','k','l',';','\'' }, r3[] = { 'z','x','c','v','b','n','m',',','.','/' };
    static const uint32_t acc[5][13] = {
        { 0xE0,0xE1,0xE2,0xE4,0xE6,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF },
        { 0xF2,0xF3,0xF4,0xF5,0xF6,0x153,0xF9,0xFA,0xFB,0xFC,0xE7,0xF1,0xDF },
        { 0xC0,0xC1,0xC2,0xC4,0xC6,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF },
        { 0xD2,0xD3,0xD4,0xD5,0xD6,0x152,0xD9,0xDA,0xDB,0xDC,0xC7,0xD1,0xA1 },
        { 0xBF,0xAA,0xBA,0x20AC,0xA2,0xA3 } };
    static const int acc_n[5] = { 13, 13, 13, 13, 6 };
    static const uint32_t sign[3][13] = {
        { '!','?','&','"','\'','~',';','@','_','+','-','*','/' },
        { '=',0x2190,0x2192,0x2191,0x2193,'(',')','{','}','%','#','$',0xA2 },
        { 0xA3,0xB0,'|',0xAB,0xBB,0x201E,0x263A } };
    static const int sign_n[3] = { 13, 13, 7 };
    if (c == 0x2019 || c == 0xB4 || c == '`') c = '\'';           /* (the PC's other apostrophes) */
    for (int i = 0; i < 12; i++) if (row0[i] == c) { *k = (Key){ 0, -1, 39 + 16 * i, 71 }; return 1; }
    uint32_t lc = c >= 'A' && c <= 'Z' ? c + 32 : c;
    int up = c >= 'A' && c <= 'Z' ? 1 : c >= 'a' && c <= 'z' ? 0 : -1;
    for (int i = 0; i < 12; i++) if (r1[i] == lc) { *k = (Key){ 0, up, 47 + 16 * i, 88 }; return 1; }
    for (int i = 0; i < 11; i++) if (r2[i] == lc) { *k = (Key){ 0, up, 55 + 16 * i, 104 }; return 1; }
    for (int i = 0; i < 10; i++) if (r3[i] == lc) { *k = (Key){ 0, up, 63 + 16 * i, 120 }; return 1; }
    for (int r = 0; r < 5; r++) for (int i = 0; i < acc_n[r]; i++) if (acc[r][i] == c) { *k = (Key){ 1, -1, 31 + 16 * i, 64 + 16 * r }; return 1; }
    for (int r = 0; r < 3; r++) for (int i = 0; i < sign_n[r]; i++) if (sign[r][i] == c) { *k = (Key){ 2, -1, 31 + 16 * i, 80 + 16 * r }; return 1; }
    return 0;
}

/* A key is held 2 frames, then let go 3 (the frame the hold ends and LET_GO_FRAMES more, the
 * keyboard redrawn for the next press's page and case): the game looks at the touch screen every
 * other frame, so 1 of either misses keys. Any slower and letters typed at a typist's pace queue
 * up behind each other. */
enum { TAP_FRAMES = 2, LET_GO_FRAMES = 2 };
static void tap(int x, int y) { g_tap_x = x; g_tap_y = y; g_tap_frames = TAP_FRAMES; }

/* A key of the keyboard (grey 0x383838) or the one under the cursor (0x515151) */
#define KEY_AT(px, x, y) (((px)[(y) * 256 + (x)] & 0xFFFFFF) == 0x383838 || ((px)[(y) * 256 + (x)] & 0xFFFFFF) == 0x515151)

int name_keys_frame(int creating, const uint32_t* px) {
    /* the keyboard: its bottom row's keys (A/1, the accents, @, space, the arrow back, OK) */
    int keys = 0;
    if (creating) { static const int bx[] = { 35, 60, 83, 139, 196, 219 }; for (int i = 0; i < 6; i++) keys += KEY_AT(px, bx[i], 150); }
    g_on = keys >= 4;
    if (!g_on) { g_n = 0; g_tries = 0; g_tap_frames = g_tap_wait = 0; return 0; }
    if (g_tap_frames > 0) { if (--g_tap_frames == 0) g_tap_wait = LET_GO_FRAMES; return 1; }
    if (g_tap_wait > 0) { g_tap_wait--; return 1; }
    if (!g_n) return 1;
    int page = KEY_AT(px, 30, 58) ? 1 : KEY_AT(px, 30, 75) ? 2 : 0;   /* the accents' first row is higher, the signs' lower, than the letters' second */
    int ink = 0;                                                  /* A..Z: their tops in the row Q..P, where a..z have none */
    for (int x = 40; x < 200; x++) ink += ((px[85 * 256 + x] >> 16) & 255) > 150;
    int upper = ink > 35, done = 1;
    uint32_t c = g_q[0];
    Key k;
    if (c == '\b') tap(196, 144);                                 /* the arrow back */
    else if (c == '\n') tap(219, 144);                            /* OK */
    else if (c == ' ') tap(139, 144);
    else if (!key_for(c, &k)) ;                                   /* not on the game's keyboard */
    else if (k.page != page) { tap(k.page == 0 ? 35 : k.page == 1 ? 60 : 83, 144); done = 0; }   /* A/1, the accents, @ */
    else if (k.upper >= 0 && k.upper != upper) { if (k.upper) tap(39, 120); else tap(35, 104); done = 0; }   /* Shift; Caps (off) */
    else tap(k.x, k.y);
    if (!done && ++g_tries > 6) done = 1;                         /* (the page didn't come: this one is left out) */
    if (done) { g_tries = 0; memmove(g_q, g_q + 1, (size_t)--g_n * sizeof g_q[0]); }
    return 1;
}

int name_keys_touch(int* x, int* y) {
    if (!g_tap_frames) return 0;
    *x = g_tap_x; *y = g_tap_y;
    return 1;
}
