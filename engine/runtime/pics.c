/* Pictures for a language file: see pics.h.
 *
 * File (made from the player's two ROMs, never hosted): "DQPX" u32 version (2) u32 maps u32 sheets, then
 *   per map: u32 length (a multiple of 32) u32 cells, the English map, then per cell: u16 entry index
 *            u8 bank u8 0 u16 the English entry, the English tile (32 bytes), the pixels drawn (32 bytes)
 *   per sheet: u32 length (a multiple of 32), the English tiles, their twins */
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
static int16_t* g_owner;                         /* per block: the place (+1) that swaps it */
static Place g_place[MAXPLACE]; static int g_nplace;
static int g_log = -1;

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
    if (ver != 2 || nmap > 100000 || nsheet > 100000) return 0;
    uint8_t* f = malloc(n); if (!f) return 0;
    memcpy(f, data, n);
    uint32_t cnt = nmap + nsheet;
    Pair* pr = calloc(cnt ? cnt : 1, sizeof *pr);
    if (!pr) { free(f); return 0; }
    size_t o = 16, ncell = 0; uint64_t total = 0; uint32_t np = 0;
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
    o = 16; ncell = 0;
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
    return 1;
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
        if (memcmp(u, t, 32) && !memcmp(blk(b), u, 32)) { g_owner[b] = (int16_t)(k + 1); g_pic_blk[b] = t; }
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
    if (!nch) return;
    /* the places with a changed block: checked again; anchors among the changed: new places */
    memset(dirty, 0, MAXPLACE);
    for (int i = 0; i < nch; i++) {
        int b = changed[i];
        if (g_owner[b]) dirty[g_owner[b] - 1] = 1;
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
}
