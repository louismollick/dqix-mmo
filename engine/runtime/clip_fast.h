/* Trivial-accept / trivial-reject fast paths for gpu3d.c's frustum clipper.
 * Most DS polygons lie wholly inside [-w, +w] on all three axes (or outside on
 * one half-space); skipping the 6 per-axis Vtx[10] struct copies preserves the
 * exact hardware color quantization and vertex coordinates. */
#pragma once

static inline int clip_plane_trivial(Vtx* v, int n, int clipstart, int comp) {
    int any = 0, hi = 1, lo = 1;
    for (int i = 0; i < n; i++) {
        s32 p = v[i].pos[comp], w = v[i].pos[3];
        int gt = p > w, lt = p < -w;
        if (i >= clipstart) any |= gt | lt;
        hi &= gt;
        lo &= lt;
    }
    if (!any) {
        for (int i = 0; i < n; i++)
            for (int k = 0; k < 3; k++) { v[i].col[k] &= ~0xFFF; v[i].col[k] += 0xFFF; }
        return n;
    }
    if (hi || lo) return 0;
    return -1;
}

static inline int clip_polygon_fast(Vtx* v, int n, int clipstart, u32 attr) {
    int any_out = 0, all_mask = 0x3F;
    for (int i = 0; i < n; i++) {
        s32 w = v[i].pos[3], nw = -w;
        s32 x = v[i].pos[0], y = v[i].pos[1], z = v[i].pos[2];
        int m = (z > w) | ((z < nw) << 1) | ((y > w) << 2) | ((y < nw) << 3) | ((x > w) << 4) | ((x < nw) << 5);
        if (i >= clipstart) any_out |= m;
        all_mask &= m;
    }
    if (all_mask) return 0;
    if ((any_out & 1) && !(attr & (1u << 12))) return 0;
    if (!any_out) {
        for (int i = 0; i < n; i++)
            for (int k = 0; k < 3; k++) { v[i].col[k] &= ~0xFFF; v[i].col[k] += 0xFFF; }
        return n;
    }
    return -1;
}
