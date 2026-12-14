/* Lean shaders and uniform-location caching for gl_render.c:
 * 1. gl_fast_uloc(): caches glGetUniformLocation() by (program, literal pointer),
 *    eliminating ~85 WASM->JS->WebGL lookups per frame.
 * 2. FS_POST_FAST: exact ring-order early-out for silhouette outlines (checks
 *    r^2 = 1, 2, 4, 5 within u_ow + 0.5 instead of a 7x7 loop with sqrt).
 * 3. VS_SCREEN_PLAIN / FS_SCREEN_PLAIN: 3-line sharp-bilinear shader used by
 *    gl_fast_compose.h for plain web presentation. */
#pragma once

static GLint gl_fast_uloc(GLuint prog, const char* name) {
    enum { N = 512 };
    static struct { GLuint prog; const char* name; GLint loc; } tab[N];
    uint32_t h = (prog * 2654435761u ^ (uint32_t)((uintptr_t)name * 2246822519u)) & (N - 1);
    for (int k = 0; k < N; k++) {
        uint32_t i = (h + (uint32_t)k) & (N - 1);
        if (tab[i].prog == prog && tab[i].name == name) return tab[i].loc;
        if (!tab[i].prog) {
            GLint loc = p_glGetUniformLocation(prog, name);
            tab[i].prog = prog;
            tab[i].name = name;
            tab[i].loc = loc;
            return loc;
        }
    }
    return p_glGetUniformLocation(prog, name);
}

static const char* FS_POST_FAST =
    "#version 330 core\n"
    "in vec2 v_uv; out vec4 o_color;\n"
    "uniform sampler2D u_color; uniform sampler2D u_attr; uniform sampler2D u_depth;\n"
    "uniform int u_edge; uniform vec3 u_edgecol[8]; uniform int u_scale; uniform int u_aa;\n"
    "uniform float u_ow;\n"
    "uniform int u_fog; uniform int u_fog_alpha_only; uniform vec4 u_fogcol; uniform float u_fogtab[32];\n"
    "uniform int u_fogoff; uniform int u_fogshift; uniform int u_wbuf;\n"
    "bool edge_hit(ivec2 p, ivec2 sz, float id, float d, ivec2 o) {\n"
    "  ivec2 q = p + o;\n"
    "  if (q.x < 0 || q.y < 0 || q.x >= sz.x || q.y >= sz.y) return false;\n"
    "  vec4 an = texelFetch(u_attr, q, 0);\n"
    "  return abs(an.r - id) > 0.004 && d < texelFetch(u_depth, q, 0).r;\n"
    "}\n"
    "void main() {\n"
    "  ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "  vec4 c = texelFetch(u_color, p, 0); vec4 at = texelFetch(u_attr, p, 0);\n"
    "  if (u_edge != 0 && u_ow > 0.0 && at.b > 0.5 && at.a > 0.5) {\n"
    "    float id = at.r; float d = texelFetch(u_depth, p, 0).r;\n"
    "    ivec2 sz = textureSize(u_color, 0);\n"
    "    float lim = u_ow + 0.5;\n"
    "    float best = 1e9;\n"
    "    if (edge_hit(p, sz, id, d, ivec2(-1, 0)) || edge_hit(p, sz, id, d, ivec2(1, 0)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(0, -1)) || edge_hit(p, sz, id, d, ivec2(0, 1))) {\n"
    "      best = 1.0;\n"
    "    } else if (lim > 1.4142135 && (\n"
    "        edge_hit(p, sz, id, d, ivec2(-1, -1)) || edge_hit(p, sz, id, d, ivec2(1, -1)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(-1, 1))  || edge_hit(p, sz, id, d, ivec2(1, 1)))) {\n"
    "      best = 1.41421356;\n"
    "    } else if (lim > 2.0 && (\n"
    "        edge_hit(p, sz, id, d, ivec2(-2, 0)) || edge_hit(p, sz, id, d, ivec2(2, 0)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(0, -2)) || edge_hit(p, sz, id, d, ivec2(0, 2)))) {\n"
    "      best = 2.0;\n"
    "    } else if (lim > 2.2360679 && (\n"
    "        edge_hit(p, sz, id, d, ivec2(-2, -1)) || edge_hit(p, sz, id, d, ivec2(2, -1)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(-2, 1))  || edge_hit(p, sz, id, d, ivec2(2, 1)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(-1, -2)) || edge_hit(p, sz, id, d, ivec2(1, -2)) ||\n"
    "        edge_hit(p, sz, id, d, ivec2(-1, 2))  || edge_hit(p, sz, id, d, ivec2(1, 2)))) {\n"
    "      best = 2.23606798;\n"
    "    } else if (lim > 2.8284271) {\n"
    "      int R = int(ceil(lim)) - 1; float lim2 = lim * lim; float best2 = lim2;\n"
    "      for (int y = -R; y <= R; y++) for (int x = -R; x <= R; x++) {\n"
    "        float d2 = float(x * x + y * y);\n"
    "        if (d2 <= 5.5 || d2 >= best2) continue;\n"
    "        if (edge_hit(p, sz, id, d, ivec2(x, y))) best2 = d2;\n"
    "      }\n"
    "      if (best2 < lim2) best = sqrt(best2);\n"
    "    }\n"
    "    float k = clamp(lim - best, 0.0, 1.0);\n"
    "    if (k > 0.0) { int i = int(id * 63.0 + 0.5) >> 3; c = vec4(mix(c.rgb, u_edgecol[i], k), c.a); }\n"
    "  } else if (u_edge != 0 && at.b > 0.5 && at.a > 0.5) {\n"
    "    float id = at.r; float d = texelFetch(u_depth, p, 0).r;\n"
    "    ivec2 sz = textureSize(u_color, 0);\n"
    "    ivec2 o[4] = ivec2[4](ivec2(-u_scale, 0), ivec2(u_scale, 0), ivec2(0, -u_scale), ivec2(0, u_scale));\n"
    "    for (int k = 0; k < 4; k++) {\n"
    "      ivec2 q = p + o[k];\n"
    "      if (q.x < 0 || q.y < 0 || q.x >= sz.x || q.y >= sz.y) continue;\n"
    "      vec4 an = texelFetch(u_attr, q, 0);\n"
    "      if (abs(an.r - id) > 0.004 && d < texelFetch(u_depth, q, 0).r) { int i = int(id * 63.0 + 0.5) >> 3;\n"
    "        if (u_aa != 0) { vec4 b = texelFetch(u_color, q, 0); c = vec4(b.a > 0.0 ? mix(b.rgb, u_edgecol[i], 17.0 / 32.0) : u_edgecol[i], b.a > 0.0 ? max(c.a, b.a) : c.a); }\n"
    "        else c = vec4(u_edgecol[i], c.a);\n"
    "        break; }\n"
    "    }\n"
    "  }\n"
    "  if (u_fog != 0 && at.g > 0.5) {\n"
    "    float d = texelFetch(u_depth, p, 0).r;\n"
    "    int z15 = u_wbuf != 0 ? int(d * 4096.0 * 4096.0) >> 9 : int(d * 16777215.0) >> 9;\n"
    "    int step = 0x400 >> u_fogshift; float dens;\n"
    "    if (step <= 0) dens = u_fogtab[31];\n"
    "    else { int i = (z15 - u_fogoff) / step;\n"
    "      if (z15 - u_fogoff < 0) dens = u_fogtab[0]; else if (i >= 32) dens = u_fogtab[31];\n"
    "      else { float f = float((z15 - u_fogoff) - i * step) / float(step); dens = mix(u_fogtab[max(i - 1, 0)], u_fogtab[i], f); } }\n"
    "    if (dens >= 127.0) dens = 128.0; dens /= 128.0;\n"
    "    float a = c.a; vec3 rgb = c.rgb;\n"
    "    if (u_fog_alpha_only == 0) rgb = mix(rgb, u_fogcol.rgb, dens);\n"
    "    a = mix(a, u_fogcol.a, dens);\n"
    "    c = vec4(rgb, a);\n"
    "  }\n"
    "  o_color = c;\n"
    "}\n";

static const char* VS_SCREEN_PLAIN =
    "#version 330 core\n"
    "in vec2 a_pos; out vec2 v_t;\n"
    "uniform vec4 u_rect; uniform vec4 u_uv; uniform vec2 u_tsz;\n"
    "void main() {\n"
    "  gl_Position = vec4(u_rect.xy + a_pos * u_rect.zw, 0.0, 1.0);\n"
    "  v_t = (u_uv.xy + a_pos * u_uv.zw) * u_tsz - 0.5;\n"
    "}\n";

static const char* FS_SCREEN_PLAIN =
    "#version 330 core\n"
    "in vec2 v_t; out vec4 o_color;\n"
    "uniform sampler2D u_src;\n"
    "uniform vec2 u_sharp, u_inv_tsz, u_lo, u_hi;\n"
    "uniform float u_mul;\n"
    "void main() {\n"
    "  vec2 i = floor(v_t);\n"
    "  vec2 f = clamp((v_t - i - 0.5) * u_sharp + 0.5, 0.0, 1.0);\n"
    "  vec2 uv = clamp((i + 0.5 + f) * u_inv_tsz, u_lo, u_hi);\n"
    "  o_color = vec4(textureLod(u_src, uv, 0.0).rgb * u_mul, 1.0);\n"
    "}\n";

static GLuint prog_screen_plain;
static void gl_fast_compose_forget(void);

static inline const char* gl_fast_fs_post(const char* orig) {
    const char* c = getenv("DQIX_GLSAME_CHECK");
    return (c && *c && *c != '0') ? orig : FS_POST_FAST;
}

static inline int gl_fast_fb_opaque(uint16_t disp3d, float ca) {
    int fog_on = (disp3d >> 7) & 1, fog_a = g_io[0x35A] & 31, max_f = 0;
    if (fog_on && !fog_a) for (int k = 0; k < 32; k++) if ((g_io[0x360 + k] & 127) > max_f) max_f = g_io[0x360 + k] & 127;
    return ca >= 0.5f && (!fog_on || fog_a > 0 || max_f < 120);
}

static void gl_fast_upload_toon(GLuint pp, int want_soft) {
    static uint8_t kept[2][64];
    static int valid[2];
    int pi = pp == prog_poly ? 0 : 1;
    if (!valid[pi] || memcmp(kept[pi], &g_io[0x380], 64) != 0) {
        memcpy(kept[pi], &g_io[0x380], 64);
        valid[pi] = 1;
        float toon[96], soft[96];
        for (int i = 0; i < 32; i++) {
            uint16_t c = IO16(0x380 + i * 2);
            toon[i * 3] = (float)(c & 31) / 31.0f;
            toon[i * 3 + 1] = (float)((c >> 5) & 31) / 31.0f;
            toon[i * 3 + 2] = (float)((c >> 10) & 31) / 31.0f;
        }
        p_glUniform3fv(gl_fast_uloc(pp, "u_toon"), 32, toon);
        static const float wt[5] = { 1, 2, 3, 2, 1 };
        for (int i = 0; i < 32; i++) for (int c = 0; c < 3; c++) {
            float sum = 0, ws = 0;
            for (int k = -2; k <= 2; k++) { int j = i + k; if (j < 0) j = 0; if (j > 31) j = 31; sum += toon[j * 3 + c] * wt[k + 2]; ws += wt[k + 2]; }
            soft[i * 3 + c] = sum / ws;
        }
        p_glUniform3fv(gl_fast_uloc(pp, "u_toons"), 32, soft);
    }
    p_glUniform1i(gl_fast_uloc(pp, "u_toonsoft"), want_soft);
}

static void gl_fast_upload_post_tables(void) {
    static uint8_t kept_ec[16], kept_ft[32];
    static int valid_ec, valid_ft;
    if (!valid_ec || memcmp(kept_ec, &g_io[0x330], 16) != 0) {
        memcpy(kept_ec, &g_io[0x330], 16);
        valid_ec = 1;
        float ec[24];
        for (int i = 0; i < 8; i++) {
            uint16_t c = IO16(0x330 + i * 2);
            ec[i * 3] = (float)(c & 31) / 31.0f;
            ec[i * 3 + 1] = (float)((c >> 5) & 31) / 31.0f;
            ec[i * 3 + 2] = (float)((c >> 10) & 31) / 31.0f;
        }
        p_glUniform3fv(gl_fast_uloc(prog_post, "u_edgecol"), 8, ec);
    }
    if (!valid_ft || memcmp(kept_ft, &g_io[0x360], 32) != 0) {
        memcpy(kept_ft, &g_io[0x360], 32);
        valid_ft = 1;
        float ft[32];
        for (int i = 0; i < 32; i++) ft[i] = (float)(g_io[0x360 + i] & 127);
        p_glUniform1fv(gl_fast_uloc(prog_post, "u_fogtab"), 32, ft);
    }
}

#define p_glGetUniformLocation gl_fast_uloc
