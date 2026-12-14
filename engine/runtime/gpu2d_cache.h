/* Per-engine 2D frame cache: when an engine's 2D inputs (IO registers, palette,
 * OAM, mapped VRAM, HD-text tags and display settings) have not changed since
 * the last clean frame, its 192 scanlines and HD-text slot table are already in
 * memory and do not need to be re-rendered. */
#pragma once
#include <stdint.h>

extern int g_2d_reuse[2];
extern int g_2d_reused_last[2];
extern int g_2d_pure3d_rows;

void gpu2d_cache_dirty(int eng);
void gpu2d_cache_invalidate(void);
void gpu2d_cache_mem_slow(uint32_t addr);
static inline void gpu2d_cache_mem(uint32_t addr, uint32_t diff) {
    uint32_t region = addr >> 24;
    if (__builtin_expect(region >= 5u && region <= 7u && diff != 0u, 0)) gpu2d_cache_mem_slow(addr);
}
void gpu2d_cache_vram_addr(uint32_t addr);
void gpu2d_cache_io(uint32_t off, const void* oldp, const void* newp, int size);
void gpu2d_cache_frame_start(int cap_active, int draw_skip);
void gpu2d_cache_line_done(int eng, int y);
void gpu2d_cache_label_confirmed(int eng, uint32_t inst_idx, int is_new);
void gpu2d_cache_tx_seen(const uint64_t seen[2]);
void gpu2d_cache_before_outlines(int eng);
void gpu2d_cache_frame_done(int draw_skip);
static inline int gpu2d_cache_reused(int eng) { return g_2d_reuse[eng]; }
static inline int gpu2d_cache_reused_last(int eng) { return g_2d_reused_last[eng]; }
static inline void gpu2d_cache_pure3d_row(void) { g_2d_pure3d_rows++; }
static inline int gpu2d_cache_pure3d(void) { return g_2d_pure3d_rows == 192; }
