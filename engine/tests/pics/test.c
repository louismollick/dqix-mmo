/* Standalone check of pics.c's narrow maps (file version 3), no game, no ROM: a map the game copies into a
 * screen's map itself, a few rows where it wants them (character creation's selected button and the highlighted
 * line of its menu), is found by its rows wherever they land, and its cells are drawn there and on the rows next
 * to them; and gone once the game writes something else there.
 *   sh engine/tests/pics/run.sh */
#include "pics.c"

uint8_t g_vram[0xA4000], g_io[0x2000]; uint64_t g_frame;
char* rt_getenv(const char* name) { (void)name; return NULL; }
uint8_t* vram_ptr(uint32_t addr) { uint32_t o = addr - 0x06000000u; return o < sizeof g_vram ? g_vram + o : NULL; }

static int fails;
#define CHECK(c, what) do { if (!(c)) { printf("FAIL: %s\n", what); fails++; } else printf("ok: %s\n", what); } while (0)

/* a version 3 file: no maps, no sheets, these narrow maps (4 x 2: a row of "frame", a row of "text"), each with
 * cells (index, entry, the English tile's byte, the drawn pixels' byte) */
typedef struct { uint16_t ents[8]; int nc; struct { uint16_t idx, ent; uint8_t us, px; } c[4]; } Nar;
/* (map: a full one too, 2 rows of 32 entries 0x100 + i, with one cell at mapcell: its entry, drawn 0x77) */
static size_t file_map(uint8_t* f, const Nar* n, int nn, int map, int mapcell) {
    size_t o = 0; uint32_t u;
    memcpy(f, "DQPX", 4); o = 4;
    u = 3; memcpy(f + o, &u, 4); o += 4;
    u = (uint32_t)map; memcpy(f + o, &u, 4); o += 4;
    u = 0; memcpy(f + o, &u, 4); o += 4;
    u = (uint32_t)nn; memcpy(f + o, &u, 4); o += 4;
    if (map) {
        u = 128; memcpy(f + o, &u, 4); u = 1; memcpy(f + o + 4, &u, 4); o += 8;
        for (int i = 0; i < 64; i++) { uint16_t e = (uint16_t)(0x100 + i); memcpy(f + o + 2 * i, &e, 2); }
        o += 128;
        uint16_t idx = (uint16_t)mapcell, ent = (uint16_t)(0x100 + mapcell);
        memcpy(f + o, &idx, 2); f[o + 2] = 3; f[o + 3] = 0; memcpy(f + o + 4, &ent, 2);
        memset(f + o + 6, 0, 32); memset(f + o + 38, 0x77, 32); o += 70;
    }
    for (int i = 0; i < nn; i++) {
        uint16_t w = 4, h = 2; uint32_t nc = (uint32_t)n[i].nc;
        memcpy(f + o, &w, 2); memcpy(f + o + 2, &h, 2); memcpy(f + o + 4, &nc, 4); o += 8;
        memcpy(f + o, n[i].ents, 16); o += 16;
        for (int k = 0; k < n[i].nc; k++) {
            memcpy(f + o, &n[i].c[k].idx, 2); f[o + 2] = 3; f[o + 3] = 0; memcpy(f + o + 4, &n[i].c[k].ent, 2);
            memset(f + o + 6, n[i].c[k].us, 32); memset(f + o + 38, n[i].c[k].px, 32); o += 70;
        }
    }
    return o;
}
static size_t file(uint8_t* f, const Nar* n, int nn) { return file_map(f, n, nn, 0, 0); }
#define TILE(t, v) memset(g_vram + (t) * 32, (v), 32)      /* the screen's tiles at 0 */
#define CELL(addr, ent) pic_cell(g_vram + (addr), (ent), 0x06000000u)

int main(void) {
    static uint8_t f[2048];
    /* the highlighted line: its text row (1 2 3) and, above it, blanks where the other game's letters reach */
    Nar line = { { 0, 0, 0, 0, 1, 2, 3, 0 }, 2, { { 1, 0, 0, 0x11 }, { 5, 2, 0x55, 0x22 } } };
    CHECK(pics_load(f, file(f, &line, 1)), "a version 3 file loads");
    TILE(2, 0x55);
    /* the row copied where no BG has its map: other data */
    const uint32_t map = 0xE000, at = map + 6 * 64 + 15 * 2;
    uint16_t row[4] = { 1, 2, 3, 0 };
    memcpy(g_vram + at, row, sizeof row);
    g_frame = 1; pics_frame();
    CHECK(!CELL(at + 2, 2), "not where no BG has its map");
    /* engine A's BG1 has its map at 0xE000; the row at column 15 of row 6: across two 32-byte blocks */
    uint16_t cnt = (0xE000 / 0x800) << 8; memcpy(g_io + 0x0A, &cnt, 2);
    g_io[1] = 0x02;                                                    /* (DISPCNT: BG1 on) */
    g_frame = 2; pics_frame();
    const PicCell* c = CELL(at + 2, 2);
    CHECK(c && c->px[0] == 0x22, "the row's own cell, where the game copied the row");
    c = CELL(at + 2 - 64, 0);
    CHECK(c && c->px[0] == 0x11, "the cell above it, over the blank the copy left there");
    CHECK(!CELL(at + 4, 3), "no cell where the file has none");
    CHECK(!CELL(at + 2, 7), "no cell over another entry");
    TILE(2, 0x66);
    CHECK(!CELL(at + 2, 2), "no cell over another tile");
    TILE(2, 0x55);
    /* the game moves the line: gone from row 6, found on row 9 */
    memset(g_vram + at, 0, sizeof row);
    const uint32_t at2 = map + 9 * 64 + 15 * 2;
    memcpy(g_vram + at2, row, sizeof row);
    g_frame = 3; pics_frame();
    CHECK(!CELL(at + 2 - 64, 0), "gone where the row was (the blank above it too)");
    c = CELL(at2 + 2, 2);
    CHECK(c && c->px[0] == 0x22, "found where it went");
    /* the game rewrites the row's second half only (column 16 on: the next block), then puts it back: found again,
     * though its key is in the half that never changed */
    uint16_t junk = 9; memcpy(g_vram + at2 + 2, &junk, 2);
    g_frame = 31; pics_frame();
    CHECK(!CELL(at2 + 2 - 64, 0), "gone while the row is changed");
    memcpy(g_vram + at2, row, sizeof row);
    g_frame = 32; pics_frame();
    c = CELL(at2 + 2, 2);
    CHECK(c && c->px[0] == 0x22, "found again once its other half is back");
    /* a row that would run past its screen map's row is someone else's entries */
    memset(g_vram + at2, 0, sizeof row);
    memcpy(g_vram + map + 3 * 64 + 30 * 2, row, sizeof row);
    g_frame = 4; pics_frame();
    CHECK(!CELL(map + 3 * 64 + 32 * 2, 2), "not across the end of a map row");
    memset(g_vram + map, 0, 0x800);

    /* two buttons with the same frame row (Male, Female): the one shown is found by both frames, and the other's
     * cells under its frame (a neighbour row) must not land on this one's text row, even where it has none */
    Nar male = { { 5, 6, 6, 5, 1, 2, 3, 0 }, 1, { { 5, 2, 0x55, 0x22 } } };
    Nar female = { { 5, 6, 6, 5, 7, 8, 3, 0 }, 1, { { 6, 3, 0x33, 0x44 } } };
    Nar both[2] = { female, male };
    CHECK(pics_load(f, file(f, both, 2)), "two buttons load");
    TILE(3, 0x33);
    uint16_t frame[4] = { 5, 6, 6, 5 };
    const uint32_t top = map + 4 * 64 + 7 * 2;
    memcpy(g_vram + top, frame, sizeof frame); memcpy(g_vram + top + 64, row, sizeof row);
    g_frame = 5; pics_frame();
    c = CELL(top + 64 + 2, 2);
    CHECK(c && c->px[0] == 0x22, "the shown button's text");
    CHECK(!CELL(top + 64 + 4, 3), "not the other button's, where the shown one has no cell");
    memset(g_vram + map, 0, 0x800);

    /* the row copied over a map found there (a window's choices over its message): the row's cells over the
     * map's, the map's where the row has none; and the row's still, once the map is gone */
    CHECK(pics_load(f, file_map(f, &line, 1, 1, 17)), "a map and a narrow map load");
    for (int i = 0; i < 64; i++) { uint16_t e = (uint16_t)(0x100 + i); memcpy(g_vram + map + 2 * i, &e, 2); }
    memcpy(g_vram + map + 64 + 2 * 18, row, sizeof row);           /* (row 1, column 18: the map's last block) */
    g_frame = 6; pics_frame();
    c = CELL(map + 64 + 2 * 19, 2);
    CHECK(c && c->px[0] == 0x22, "the row's cell over the map's block");
    c = CELL(map + 2 * 17, 0x111);
    CHECK(c && c->px[0] == 0x77, "the map's cell still");
    memset(g_vram + map, 0, 64);                                       /* (the map's first row goes: the map with it) */
    g_frame = 7; pics_frame();
    CHECK(!CELL(map + 2 * 17, 0x111), "the map gone");
    c = CELL(map + 64 + 2 * 19, 2);
    CHECK(c && c->px[0] == 0x22, "the row's cell still, the map gone");

    /* a version 2 file (no narrow maps): loads, and no rows are looked for */
    memcpy(f, "DQPX", 4); { uint32_t v[3] = { 2, 0, 0 }; memcpy(f + 4, v, 12); }
    CHECK(pics_load(f, 16) && g_nrkey == 0, "a version 2 file loads, no rows");
    printf(fails ? "pics: %d FAILED\n" : "pics: all ok\n", fails);
    return fails != 0;
}
