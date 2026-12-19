/* Pictures for a language file: see pics.h.
 *
 * File (made from the player's two ROMs, never hosted): "DQPX" u32 version (2 or 3) u32 maps u32 sheets
 * (3: u32 narrow maps), then
 *   per map: u32 length (a multiple of 32) u32 cells, the English map, then per cell: u16 entry index
 *            u8 bank u8 0 u16 the English entry, the English tile (32 bytes), the pixels drawn (32 bytes)
 *   per sheet: u32 length (a multiple of 32), the English tiles, their twins
 *   per narrow map (3): u16 width u16 height (in tiles) u32 cells, the English map, then its cells as a map's */
#include <stdio.h>
#include <stdlib.h>
#include "pics.h"

#define NB PICS_VB
#define MAXPLACE 128

typedef struct { uint32_t n; const uint8_t* us; const uint8_t* jp; const PicCell** cell; } Pair;   /* n: blocks; a map: cell per entry */
typedef struct { int pair, base; } Place;                                            /* a pair found at block base */
typedef struct { uint64_t h; int pair; uint32_t idx; } Anchor;                       /* a block only one pair has */

const uint8_t** g_pic_blk;
const PicCell* const** g_pic_map;
static PicCell* g_cells;
static uint8_t* g_file;
static Pair* g_pairs; static int g_npairs;
static Anchor* g_anchor; static uint32_t g_amask;
static uint8_t* g_snap;                          /* the blocks as last seen */
static int16_t* g_owner;                         /* per block: the place (+1) that swaps it; -1: narrow maps' rows */
static Place g_place[MAXPLACE]; static int g_nplace;
static int g_log = -1;

/* Narrow maps (version 3): ones the game copies into a screen's map itself, a few rows where it wants them (a
 * selected button, a menu's highlighted line), so they are never in VRAM whole. Each row with two different
 * non-zero entries (and no twin in its map) is looked for by its entries, at any even address inside one 32-entry row of a screen map a
 * BG uses (elsewhere a short row's entries turn up by chance: tiles, other data); where one is, its cells and
 * those of the rows above and below it are drawn as a map's (the game's copy leaves the English blank where the
 * other game's letters reach higher or lower). */
typedef struct { uint16_t w, h; const uint8_t* ents; const PicCell** cell; } Narrow;
typedef struct { uint32_t key; uint16_t nar, row, k; } RowKey;        /* a row by its entries k, k+1 (sorted by key) */
typedef struct { int nar, row, start; } RowPlace;                     /* a row found at VRAM offset start */
#define MAXROWS 64
#define ROWSLOTS (MAXROWS * 9)                                        /* (a row and its two neighbours: 3 blocks each) */
static Narrow* g_nar; static int g_nnar; static PicCell* g_nar_cells;
static RowKey* g_rkey; static int g_nrkey;
static RowPlace g_rplace[MAXROWS]; static int g_nrplace;
static const PicCell* g_rslot[ROWSLOTS][16]; static int g_rblk[ROWSLOTS], g_nrblk;   /* the blocks rows found use (g_owner -1) */
static uint8_t g_rfound[ROWSLOTS][16];                                /* ...and their entries a row found covers */
static const PicCell* const* g_rorig[ROWSLOTS];                       /* ...and a map's cells there (a row drawn over a map's) */
#define MAXSCR 32
static int32_t g_scr[MAXSCR]; static int g_nscr;                      /* the BGs' 2 KB screen blocks now (g_vram offsets) */
static uint16_t ent_at(const Narrow* m, int i) { uint16_t e; memcpy(&e, m->ents + 2 * i, 2); return e; }
static int by_key(const void* a, const void* b) { uint32_t x = ((const RowKey*)a)->key, y = ((const RowKey*)b)->key; return x < y ? -1 : x > y; }
static int narrow_load(const uint8_t* f, size_t n, size_t o, uint32_t nnar);

static inline const uint8_t* blk(int b) { return g_vram + (size_t)b * 32; }
static inline uint64_t hash32(const uint8_t* p) {
    uint64_t h = 0x9E3779B97F4A7C15ull, w;
    for (int i = 0; i < 32; i += 8) { memcpy(&w, p + i, 8); h = (h ^ w) * 0xFF51AFD7ED558CCDull; h ^= h >> 29; }
    return h | 1;                                /* 0: an empty slot */
}
static Anchor* anchor_slot(uint64_t h) {
    uint32_t i = (uint32_t)h & g_amask;
    while (g_anchor[i].h && g_anchor[i].h != h) i = (i + 1) & g_amask;
    return &g_anchor[i];
}
static int uniform(const uint8_t* p) { for (int i = 1; i < 32; i++) if (p[i] != p[0]) return 0; return 1; }

int pics_load(const uint8_t* data, size_t n) {
    if (n < 16 || memcmp(data, "DQPX", 4)) return 0;
    uint32_t ver, nmap, nsheet; memcpy(&ver, data + 4, 4); memcpy(&nmap, data + 8, 4); memcpy(&nsheet, data + 12, 4);
    const size_t head = ver == 3 ? 20 : 16;
    uint32_t nnar = 0; if (ver == 3 && n >= head) memcpy(&nnar, data + 16, 4);
    if ((ver != 2 && ver != 3) || n < head || nmap > 100000 || nsheet > 100000 || nnar > 65535) return 0;
    uint8_t* f = malloc(n); if (!f) return 0;
    memcpy(f, data, n);
    uint32_t cnt = nmap + nsheet;
    Pair* pr = calloc(cnt ? cnt : 1, sizeof *pr);
    if (!pr) { free(f); return 0; }
    size_t o = head, ncell = 0; uint64_t total = 0; uint32_t np = 0;
    for (; np < cnt; np++) {                                           /* the pairs; cells counted */
        uint32_t len, nc = 0; if (o + 4 > n) break;
        memcpy(&len, f + o, 4);
        if (np < nmap) { if (o + 8 > n) break; memcpy(&nc, f + o + 4, 4); o += 8; } else o += 4;
        if (len % 32 || !len || len > sizeof g_vram || o + len + (np < nmap ? 70ull * nc : len) > n) break;
        pr[np] = (Pair){ len / 32, f + o, np < nmap ? NULL : f + o + len, NULL };
        o += len + (np < nmap ? 70ull * nc : len); total += len / 32; ncell += nc;
    }
    if (np != cnt) { free(f); free(pr); return 0; }
    PicCell* cells = calloc(ncell ? ncell : 1, sizeof *cells);
    uint32_t sz = 1; while (sz < total * 2 + 16) sz <<= 1;
    Anchor* an = calloc(sz, sizeof *an);
    int ok = cells && an;
    for (uint32_t p = 0; ok && p < nmap; p++) ok = (pr[p].cell = calloc(pr[p].n * 16, sizeof *pr[p].cell)) != NULL;
    if (!ok) { for (uint32_t p = 0; p < nmap; p++) free(pr[p].cell); free(f); free(pr); free(cells); free(an); return 0; }
    if (!narrow_load(f, n, o, nnar)) { for (uint32_t p = 0; p < nmap; p++) free(pr[p].cell); free(f); free(pr); free(cells); free(an); return 0; }
    o = head; ncell = 0;
    for (uint32_t p = 0; p < nmap; p++) {                              /* the maps' cells, per entry */
        uint32_t len, nc; memcpy(&len, f + o, 4); memcpy(&nc, f + o + 4, 4); o += 8 + len;
        for (uint32_t k = 0; k < nc; k++, o += 70) {
            uint16_t idx; memcpy(&idx, f + o, 2);
            PicCell* c = &cells[ncell++];
            memcpy(&c->entry, f + o + 4, 2); c->bank = f[o + 2] & 15; memcpy(c->us, f + o + 6, 32); memcpy(c->px, f + o + 38, 32);
            if (idx < len / 2) { c->next = pr[p].cell[idx]; pr[p].cell[idx] = c; }
        }
    }
    /* anchors: the blocks exactly one pair has (and not one colour all over) */
    free(g_anchor); g_anchor = an; g_amask = sz - 1;
    for (int p = 0; p < (int)np; p++)
        for (uint32_t j = 0; j < pr[p].n; j++) {
            const uint8_t* b = pr[p].us + 32 * j;
            if (uniform(b)) continue;
            Anchor* a = anchor_slot(hash32(b));
            if (!a->h) *a = (Anchor){ hash32(b), p, j };
            else if (a->pair != p || a->idx != j) a->pair = -1;        /* in two places: no anchor */
        }
    for (int p = 0; p < g_npairs; p++) free(g_pairs[p].cell);
    free(g_file); free(g_pairs); free(g_cells);
    g_file = f; g_pairs = pr; g_npairs = (int)np; g_nplace = 0; g_cells = cells;
    if (!g_snap) g_snap = calloc(NB, 32);
    if (!g_owner) g_owner = calloc(NB, sizeof *g_owner);
    if (!g_pic_map) g_pic_map = calloc(NB, sizeof *g_pic_map);
    if (!g_pic_blk) g_pic_blk = calloc(NB, sizeof *g_pic_blk);      /* (last: the renderer looks at it) */
    if (!g_snap || !g_owner || !g_pic_map || !g_pic_blk) { g_pic_blk = NULL; g_pic_map = NULL; return 0; }
    memset(g_snap, 0, NB * 32); memset(g_owner, 0, NB * sizeof *g_owner);
    memset((void*)g_pic_map, 0, NB * sizeof *g_pic_map); memset(g_pic_blk, 0, NB * sizeof *g_pic_blk);
    g_nrplace = g_nrblk = 0;
    return 1;
}

/* The narrow maps from offset o of the file (f, n bytes, kept), and their rows' keys. 0: not as they should be. */
static int narrow_load(const uint8_t* f, size_t n, size_t o, uint32_t nnar) {
    Narrow* nar = calloc(nnar ? nnar : 1, sizeof *nar);
    size_t ncell = 0, nrow = 0, at = o;
    for (uint32_t i = 0; nar && i < nnar; i++) {                         /* (counted first) */
        uint16_t w, h; uint32_t nc;
        if (at + 8 > n) { free(nar); return 0; }
        memcpy(&w, f + at, 2); memcpy(&h, f + at + 2, 2); memcpy(&nc, f + at + 4, 4);
        if (!w || w > 32 || !h || h > 64 || at + 8 + 2ull * w * h + 70ull * nc > n) { free(nar); return 0; }
        at += 8 + 2ull * w * h + 70ull * nc; ncell += nc; nrow += h;
    }
    PicCell* cells = calloc(ncell ? ncell : 1, sizeof *cells);
    RowKey* keys = calloc(nrow ? nrow : 1, sizeof *keys);
    if (!nar || !cells || !keys) { free(nar); free(cells); free(keys); return 0; }
    int nk = 0; ncell = 0;
    for (uint32_t i = 0; i < nnar; i++) {
        Narrow* m = &nar[i]; uint32_t nc;
        memcpy(&m->w, f + o, 2); memcpy(&m->h, f + o + 2, 2); memcpy(&nc, f + o + 4, 4);
        m->ents = f + o + 8; o += 8 + 2u * m->w * m->h;
        m->cell = calloc((size_t)m->w * m->h, sizeof *m->cell);
        if (!m->cell) { for (uint32_t q = 0; q <= i; q++) free(nar[q].cell); free(nar); free(cells); free(keys); return 0; }
        for (uint32_t k = 0; k < nc; k++, o += 70) {
            uint16_t idx; memcpy(&idx, f + o, 2);
            PicCell* c = &cells[ncell++];
            memcpy(&c->entry, f + o + 4, 2); c->bank = f[o + 2] & 15; memcpy(c->us, f + o + 6, 32); memcpy(c->px, f + o + 38, 32);
            if (idx < m->w * m->h) { c->next = m->cell[idx]; m->cell[idx] = c; }
        }
        for (int r = 0; r < m->h && m->w >= 2; r++) {                  /* the rows it can be found by */
            int k = -1, other = 0, cells_near = 0;
            for (int c = 0; c < m->w; c++) { uint16_t e = ent_at(m, r * m->w + c); if (!e) continue; if (k < 0) k = c; else if (e != ent_at(m, r * m->w + k)) other = 1; }
            for (int rr = r - 1; rr <= r + 1; rr++) for (int c = 0; rr >= 0 && rr < m->h && c < m->w; c++) cells_near |= m->cell[rr * m->w + c] != NULL;
            int twin = 0;                                                 /* (a row the map has twice: which one it is, unknown) */
            for (int rr = 0; rr < m->h && !twin; rr++) twin = rr != r && !memcmp(m->ents + 2 * rr * m->w, m->ents + 2 * r * m->w, 2u * m->w);
            if (k < 0 || !other || !cells_near || twin) continue;
            memcpy(&keys[nk].key, m->ents + 2 * (r * m->w + k), 4);
            keys[nk].nar = (uint16_t)i; keys[nk].row = (uint16_t)r; keys[nk].k = (uint16_t)k; nk++;
        }
    }
    qsort(keys, (size_t)nk, sizeof *keys, by_key);
    for (int i = 0; i < g_nnar; i++) free(g_nar[i].cell);
    free(g_nar); free(g_nar_cells); free(g_rkey);
    g_nar = nar; g_nnar = (int)nnar; g_nar_cells = cells; g_rkey = keys; g_nrkey = nk;
    return 1;
}

/* The rows found: their cells (and their neighbours') where the renderer looks for a map's (g_pic_map). A row
 * the game copied over a map found there goes over that map's cells (they stay where the row has none). A row
 * found there goes first, a neighbour only where no row did (two buttons share their frame's rows: both are
 * found there, and the other button's text row must not take this one's). Made again each frame VRAM changed
 * (a map found or gone under a row) while there are rows (few). */
static int is_rslot(const PicCell* const* m) { return (const void*)m >= (const void*)g_rslot && (const void*)m < (const void*)(g_rslot + ROWSLOTS); }
static void rows_apply(void) {
    for (int i = 0; i < g_nrblk; i++) {
        int b = g_rblk[i];
        if (g_pic_map[b] != (const PicCell* const*)g_rslot[i]) continue;          /* (a map's again: swapped since) */
        if (g_owner[b] == -1) { g_owner[b] = 0; g_pic_map[b] = NULL; } else g_pic_map[b] = g_rorig[i];
    }
    g_nrblk = 0;
    for (int pass = 0; pass < 2; pass++)
    for (int p = 0; p < g_nrplace; p++) {
        const RowPlace* pl = &g_rplace[p]; const Narrow* m = &g_nar[pl->nar];
        for (int rr = pl->row - 1; rr <= pl->row + 1; rr++)
            for (int c = 0; rr >= 0 && rr < m->h && c < m->w && (rr == pl->row) == !pass; c++) {
                const PicCell* head = m->cell[rr * m->w + c];
                long off = pl->start + (long)(rr - pl->row) * 64 + 2 * c;
                if ((pass && !head) || off < 0 || off >= (long)sizeof g_vram) continue;
                int b = (int)(off >> 5), i;
                if (is_rslot(g_pic_map[b])) i = (int)((g_pic_map[b] - (const PicCell* const*)g_rslot[0]) / 16);
                else {
                    if (g_nrblk == ROWSLOTS) continue;
                    i = g_nrblk++; g_rblk[i] = b; g_rorig[i] = g_pic_map[b]; memset(g_rfound[i], 0, sizeof g_rfound[0]);
                    if (g_pic_map[b]) memcpy(g_rslot[i], g_pic_map[b], sizeof g_rslot[0]); else memset(g_rslot[i], 0, sizeof g_rslot[0]);
                    if (!g_owner[b]) g_owner[b] = -1;
                    g_pic_map[b] = (const PicCell* const*)g_rslot[i];
                }
                int e = (int)(off & 31) >> 1;
                if (!pass) { g_rfound[i][e] = 1; if (head) g_rslot[i][e] = head; }
                else if (!g_rfound[i][e] && !g_rslot[i][e]) g_rslot[i][e] = head;
            }
    }
}
static int in_screen(long off) { for (int i = 0; i < g_nscr; i++) if (off >= g_scr[i] && off < g_scr[i] + 0x800) return 1; return 0; }
static int row_there(const Narrow* m, int row, long start) {
    return in_screen(start) && ((start & 63) >> 1) + m->w <= 32 && !memcmp(g_vram + start, m->ents + 2 * row * m->w, 2u * m->w);
}
/* The screen blocks of the maps the BGs turned on show (BGxCNT, and DISPCNT's map base on engine A); 1 when they changed */
static int screens_now(void) {
    int32_t s[MAXSCR]; int n = 0;
    for (int eng = 0; eng < 2; eng++) {
        uint32_t disp; memcpy(&disp, &g_io[eng * 0x1000], 4);
        for (int bg = 0; bg < 4; bg++) {
            if (!(disp & (0x100u << bg))) continue;                           /* (off: its BGxCNT points anywhere) */
            uint16_t cnt; memcpy(&cnt, &g_io[eng * 0x1000 + 8 + bg * 2], 2);
            uint32_t base = (eng ? 0x06200000u : 0x06000000u) + ((cnt >> 8) & 31) * 0x800u + (eng ? 0 : ((disp >> 27) & 7) * 0x10000u);
            for (int k = 0; k < ((cnt >> 14) == 3 ? 4 : (cnt >> 14) ? 2 : 1) && n < MAXSCR; k++) {
                const uint8_t* p = vram_ptr(base + 0x800u * k);
                if (p && p >= g_vram && p + 0x800 <= g_vram + sizeof g_vram) s[n++] = (int32_t)(p - g_vram);
            }
        }
    }
    int same = n == g_nscr && !memcmp(s, g_scr, sizeof *s * (size_t)n);
    memcpy(g_scr, s, sizeof *s * (size_t)n); g_nscr = n;
    return !same;
}
/* After the VRAM blocks in changed (nch of them) changed (rescan: or the BGs' screens did): rows gone, rows found. */
static void rows_frame(const int* changed, int nch, int rescan) {
    static int all[MAXSCR * 64];
    if (rescan) { nch = 0; for (int i = 0; i < g_nscr; i++) for (int b = 0; b < 64; b++) all[nch++] = g_scr[i] / 32 + b; changed = all; }
    int moved = 0;
    for (int p = g_nrplace - 1; p >= 0; p--)
        if (!row_there(&g_nar[g_rplace[p].nar], g_rplace[p].row, g_rplace[p].start)) {
            if (g_log) fprintf(stderr, "[pics] f%llu gone: narrow %d row %d at %x\n", (unsigned long long)g_frame, g_rplace[p].nar, g_rplace[p].row, g_rplace[p].start);
            g_rplace[p] = g_rplace[--g_nrplace]; moved = 1;
        }
    long last = -1;
    for (int i = 0; i < nch; i++) {
        /* the whole 32-entry map row the block is half of: a row found there can have its key in the other half */
        long r0 = (long)changed[i] * 32 & ~63L;
        if (r0 == last || !in_screen(r0)) continue;
        last = r0;
        for (long o = r0; o < r0 + 64 && o + 4 <= (long)sizeof g_vram; o += 2) {
            RowKey want; memcpy(&want.key, g_vram + o, 4);
            if (!want.key) continue;
            const RowKey* k = bsearch(&want, g_rkey, (size_t)g_nrkey, sizeof *g_rkey, by_key);
            if (!k) continue;
            while (k > g_rkey && k[-1].key == want.key) k--;
            for (; k < g_rkey + g_nrkey && k->key == want.key; k++) {
                long start = o - 2 * k->k; int known = 0;
                if (!row_there(&g_nar[k->nar], k->row, start)) continue;
                for (int p = 0; p < g_nrplace; p++) known |= g_rplace[p].nar == k->nar && g_rplace[p].row == k->row && g_rplace[p].start == start;
                if (known || g_nrplace == MAXROWS) continue;
                g_rplace[g_nrplace++] = (RowPlace){ k->nar, k->row, (int)start }; moved = 1;
                if (g_log) fprintf(stderr, "[pics] f%llu found: narrow %d row %d at %lx\n", (unsigned long long)g_frame, k->nar, k->row, start);
            }
        }
    }
    if (moved || g_nrplace) rows_apply();
}

/* how many of the pair's blocks are there at base */
static uint32_t matches(const Pair* p, int base) {
    uint32_t m = 0;
    for (uint32_t j = 0; j < p->n; j++) {
        int b = base + (int)j;
        if (b >= 0 && b < NB && !memcmp(blk(b), p->us + 32 * j, 32)) m++;
    }
    return m;
}
static void unswap(int k) {
    const Place* pl = &g_place[k]; const Pair* p = &g_pairs[pl->pair];
    for (uint32_t j = 0; j < p->n; j++) {
        int b = pl->base + (int)j;
        if (b >= 0 && b < NB && g_owner[b] == k + 1) { g_owner[b] = 0; g_pic_blk[b] = NULL; g_pic_map[b] = NULL; }
    }
}
static void swap(int k) {
    const Place* pl = &g_place[k]; const Pair* p = &g_pairs[pl->pair];
    for (uint32_t j = 0; j < p->n; j++) {
        int b = pl->base + (int)j;
        if (b < 0 || b >= NB) continue;
        const uint8_t* u = p->us + 32 * j;
        if (p->cell) {                                               /* a map: its cells (each checked when drawn) */
            g_owner[b] = (int16_t)(k + 1); g_pic_map[b] = (const PicCell* const*)&p->cell[16 * j];
            continue;
        }
        const uint8_t* t = p->jp + 32 * j;
        if (memcmp(u, t, 32) && !memcmp(blk(b), u, 32)) { if (g_owner[b] < 0) g_pic_map[b] = NULL; g_owner[b] = (int16_t)(k + 1); g_pic_blk[b] = t; }
        else if (g_owner[b] == k + 1) { g_owner[b] = 0; g_pic_blk[b] = NULL; }
    }
}
static void drop(int k) {
    unswap(k);
    if (g_log) fprintf(stderr, "[pics] f%llu gone: pair %d (%s) at block %d\n", (unsigned long long)g_frame, g_place[k].pair,
                       g_pairs[g_place[k].pair].cell ? "map" : "sheet", g_place[k].base);
    int last = g_nplace - 1;
    if (k != last) {                                                   /* the last place moves to k */
        unswap(last); g_place[k] = g_place[last]; g_nplace--; swap(k);
    } else g_nplace--;
}

void pics_frame(void) {
    if (!g_pic_blk) return;
    if (g_log < 0) g_log = getenv("DQIX_PICLOG") != NULL;
    static int changed[NB]; static uint8_t dirty[MAXPLACE];
    int nch = 0;
    for (int b = 0; b < NB; b++) {
        const uint8_t* s = blk(b); uint8_t* d = g_snap + (size_t)b * 32;
        if (memcmp(s, d, 32)) { memcpy(d, s, 32); changed[nch++] = b; }
    }
    int rescan = g_nrkey && screens_now();
    if (!nch && !rescan) return;
    /* the places with a changed block: checked again; anchors among the changed: new places */
    memset(dirty, 0, MAXPLACE);
    for (int i = 0; i < nch; i++) {
        int b = changed[i];
        if (g_owner[b] > 0) dirty[g_owner[b] - 1] = 1;
        for (int k = 0; k < g_nplace; k++)
            if (!dirty[k] && b >= g_place[k].base && b < g_place[k].base + (int)g_pairs[g_place[k].pair].n) dirty[k] = 1;
    }
    for (int k = g_nplace - 1; k >= 0; k--) {
        if (!dirty[k]) continue;
        const Pair* p = &g_pairs[g_place[k].pair];
        if (matches(p, g_place[k].base) * 2 < p->n) drop(k); else swap(k);
    }
    for (int i = 0; i < nch; i++) {
        int b = changed[i];
        const uint8_t* s = blk(b);
        if (uniform(s)) continue;
        Anchor* a = anchor_slot(hash32(s));
        if (!a->h || a->pair < 0 || memcmp(g_pairs[a->pair].us + 32 * a->idx, s, 32)) continue;
        int base = b - (int)a->idx, known = 0;
        for (int k = 0; k < g_nplace; k++) if (g_place[k].pair == a->pair && g_place[k].base == base) known = 1;
        if (known || g_nplace >= MAXPLACE) continue;
        const Pair* p = &g_pairs[a->pair];
        uint32_t m = matches(p, base);
        if (m * 2 < p->n) continue;
        g_place[g_nplace] = (Place){ a->pair, base };
        swap(g_nplace++);
        if (g_log) fprintf(stderr, "[pics] f%llu found: pair %d (%s) at block %d (%u of %u blocks)\n", (unsigned long long)g_frame, a->pair,
                           p->cell ? "map" : "sheet", base, m, p->n);
    }
    if (g_nrkey) rows_frame(changed, nch, rescan);
}
