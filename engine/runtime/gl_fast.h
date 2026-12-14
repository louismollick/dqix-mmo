/* Lean shaders and uniform-location caching for gl_render.c:
 * 1. gl_fast_uloc(): caches glGetUniformLocation() by (program, literal pointer),
 *    eliminating ~85 WASM->JS->WebGL lookups per frame.
 * 2. FS_POST_FAST: exact ring-order early-out for silhouette outlines (checks
 *    r^2 = 1, 2, 4, 5 within u_ow + 0.5 instead of a 7x7 loop with sqrt).
 * 3. gl_fast_present_plain(): 3-line sharp-bilinear shader for plain web
 *    presentation (no LCD filter, shell, backdrop, or minification), avoiding
 *    FS_SCREEN's 260-line uber-shader on full-resolution canvases. */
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

static int gl_fast_present_plain(const GlPresent* v, int minify, int ghost) {
    if (!prog_screen_plain || v->held || v->lcd || v->shell || v->fill_on ||
        v->bd_alpha > 0.0f || v->bd_white > 0.0f || minify || ghost ||
        v->bclip[1] > 0.0f || v->win_w <= 0 || v->win_h <= 0)
        return 0;
    int has_top = v->top[2] > 0.0f && v->top[3] > 0.0f;
    int has_bot = v->bot[2] > 0.0f && v->bot[3] > 0.0f;
    /* Overlapping translucent screens fall back to FS_SCREEN for exact blending. */
    if (has_top && has_bot && v->alpha > 0.0f && v->alpha < 0.999f) return 0;

    float texw = (float)(256 + 2 * g_wside);
    float tsz_x = (float)g_fb3_w, tsz_y = (float)(g_fb_h * 2);
    float inv_x = 1.0f / tsz_x, inv_y = 1.0f / tsz_y;
    float W = (float)v->win_w, H = (float)v->win_h;

    /* Skip full-window clear when one screen fills the entire canvas. */
    int covers = 0;
    if (has_top && !has_bot) {
        float x0 = v->ox + v->top[0] * v->sc, y0 = v->oy + v->top[1] * v->sc;
        covers = x0 <= 0.0f && y0 <= 0.0f && x0 + v->top[2] * v->sc >= W && y0 + v->top[3] * v->sc >= H;
    } else if (has_bot && !has_top) {
        float x0 = v->ox + v->bot[0] * v->sc, y0 = v->oy + v->bot[1] * v->sc;
        covers = x0 <= 0.0f && y0 <= 0.0f && x0 + v->bot[2] * v->sc >= W && y0 + v->bot[3] * v->sc >= H;
    }
    if (!covers) { p_glClearColor(0.0f, 0.0f, 0.0f, 1.0f); p_glClear(GL_COLOR_BUFFER_BIT); }

    GLuint P = prog_screen_plain;
    p_glUseProgram(P);
    p_glUniform1i(gl_fast_uloc(P, "u_src"), 0);
    p_glUniform2f(gl_fast_uloc(P, "u_tsz"), tsz_x, tsz_y);
    p_glUniform2f(gl_fast_uloc(P, "u_inv_tsz"), inv_x, inv_y);
    p_glUniform1f(gl_fast_uloc(P, "u_mul"), 1.0f - v->dim);
    p_glBindVertexArray(vao_quad);

    /* Draw back screen first, then front screen (matches FS_SCREEN's u_front). */
    int order[2] = { v->front ? 0 : 1, v->front ? 1 : 0 };
    for (int k = 0; k < 2; k++) {
        int bot = order[k];
        const float* r = bot ? v->bot : v->top;
        const float* tx = bot ? v->botx : v->topx;
        if (r[2] <= 0.0f || r[3] <= 0.0f) continue;
        float x0 = v->ox + r[0] * v->sc, y1 = v->oy + (r[1] + r[3]) * v->sc;
        float rw = r[2] * v->sc, rh = r[3] * v->sc;
        p_glUniform4f(gl_fast_uloc(P, "u_rect"), x0 / W * 2.0f - 1.0f, 1.0f - y1 / H * 2.0f, rw / W * 2.0f, rh / H * 2.0f);
        float u0 = tx[0] / texw, uw = tx[1] / texw, v0 = bot ? 0.0f : 0.5f;
        p_glUniform4f(gl_fast_uloc(P, "u_uv"), u0, v0, uw, 0.5f);
        float duv_x = tx[1] / (r[2] * v->sc * texw);
        float duv_y = 192.0f / (r[3] * v->sc * 384.0f);
        float sx = 1.0f / fmaxf(duv_x * tsz_x, 1e-4f);
        float sy = 1.0f / fmaxf(duv_y * tsz_y, 1e-4f);
        p_glUniform2f(gl_fast_uloc(P, "u_sharp"), sx, sy);
        p_glUniform2f(gl_fast_uloc(P, "u_lo"), u0 + 0.5f * inv_x, v0 + 0.5f * inv_y);
        p_glUniform2f(gl_fast_uloc(P, "u_hi"), u0 + uw - 0.5f * inv_x, v0 + 0.5f - 0.5f * inv_y);
        p_glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    return 1;
}

#define p_glGetUniformLocation gl_fast_uloc
