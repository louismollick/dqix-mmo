/* Fast paths for ARM9 DTCM and untagged main-RAM accesses (mem.c).
 * Skips watchpoint/IO/overlay/tag-table slow paths on the common case. */
#pragma once
#include <stdint.h>
#include <string.h>
#include "nds.h"
#include "text_hd.h"
#include "upstream_globals.h"

static inline int mem_fast_read8(uint32_t a, uint8_t* out) {
    if (__builtin_expect(g_mem_rwatch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { *out = g_dtcm[a & (DTCM_SIZE - 1)]; return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) { *out = g_main_ram[a & (MAIN_RAM_SIZE - 1)]; return 1; }
    return 0;
}

static inline int mem_fast_read16(uint32_t a, uint16_t* out) {
    if (__builtin_expect(g_mem_rwatch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { memcpy(out, &g_dtcm[a & (DTCM_SIZE - 1)], 2); return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) { memcpy(out, &g_main_ram[a & (MAIN_RAM_SIZE - 1)], 2); return 1; }
    return 0;
}

static inline int mem_fast_read32(uint32_t a, uint32_t* out) {
    if (__builtin_expect(g_mem_rwatch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { memcpy(out, &g_dtcm[a & (DTCM_SIZE - 1)], 4); return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) { memcpy(out, &g_main_ram[a & (MAIN_RAM_SIZE - 1)], 4); return 1; }
    return 0;
}

static inline int mem_fast_write8(uint32_t a, uint8_t v) {
    if (__builtin_expect(g_mem_watch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { g_dtcm[a & (DTCM_SIZE - 1)] = v; return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) {
        uint32_t off = a & (MAIN_RAM_SIZE - 1);
        if (__builtin_expect((!g_tx_any || !g_tx_ram_pages[off >> 12]) && !(a >= g_overlay_area_start && a < g_overlay_area_end), 1)) {
            g_main_ram[off] = v;
            return 1;
        }
    }
    return 0;
}

static inline int mem_fast_write16(uint32_t a, uint16_t v) {
    if (__builtin_expect(g_mem_watch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { memcpy(&g_dtcm[a & (DTCM_SIZE - 1)], &v, 2); return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) {
        uint32_t off = a & (MAIN_RAM_SIZE - 1);
        if (__builtin_expect((!g_tx_any || !g_tx_ram_pages[off >> 12]) && !(a >= g_overlay_area_start && a < g_overlay_area_end), 1)) {
            memcpy(&g_main_ram[off], &v, 2);
            return 1;
        }
    }
    return 0;
}

static inline int mem_fast_write32(uint32_t a, uint32_t v) {
    if (__builtin_expect(g_mem_watch != 0, 0)) return 0;
    if (g_dtcm_enabled && (a & ~(DTCM_SIZE - 1)) == g_dtcm_base) { memcpy(&g_dtcm[a & (DTCM_SIZE - 1)], &v, 4); return 1; }
    if ((a >> 24) == 2 && !is_extra_ram(a)) {
        uint32_t off = a & (MAIN_RAM_SIZE - 1);
        if (__builtin_expect((!g_tx_any || !g_tx_ram_pages[off >> 12]) && !(a >= g_overlay_area_start && a < g_overlay_area_end), 1)) {
            memcpy(&g_main_ram[off], &v, 4);
            return 1;
        }
    }
    return 0;
}
