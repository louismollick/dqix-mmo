/* Direct-3D bypass, per-engine composition, per-texture uploads, hold dedup,
 * plain-screen present, and conditional piece mipmapping for gl_render.c. */
#pragma once
#include "gpu2d_cache.h"
#include "upstream_globals.h"

static int g_direct_3d;                 /* 1: engine 0 bypassed final_fbo; its picture is g_fb[g_fb_shown].post */
static int g_composed_mask;             /* bits 0/1: engines currently up-to-date (direct or in final_tex) */
static int g_last_lcd_on = 1;           /* lcd_on from the last gl_compose call */
static unsigned g_compose_gen = 1;
static unsigned g_hold_gen;

static void gl_fast_compose_forget(void) {
    g_direct_3d = 0;
    g_composed_mask = 0;
    g_hold_gen = 0;
    g_compose_gen++;
}

static void gl_fast_upload_rgb_now(GLuint tex, const uint32_t* src) {
    static uint32_t buf[256 * 192];
    for (int i = 0; i < 256 * 192; i++) {
        uint32_t c = src[i];
        buf[i] = (c & 0xFF00FF00u) | ((c >> 16) & 0xFFu) | ((c & 0xFFu) << 16);
    }
    p_glBindTexture(GL_TEXTURE_2D, tex);
    p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RGBA, GL_UNSIGNED_BYTE, buf);
}

static int gl_fast_hd_upload(int eng, int same_bit) {
    int n = g_tx_n[eng];
    if (!g_hd_text || !n) return 0;
    if (gl_same_tex(same_bit)) return 1;
    static int32_t inst[TX_LIST_MAX * 4];
    static uint8_t cell[TXG_CELLMAX];
    int drawn = 0;
    p_glBindTexture(GL_TEXTURE_2D, tex_atlas);
    {
        int lf, li; const uint8_t* lp;
        while (lang_cell_take(&lf, &li, &lp)) {
            int c = txg_cell(lf, li), cx, cy, cw, ch; txg_cell_rect(c, &cx, &cy, &cw, &ch);
            if (li == LANG_EMPTY_CELL && lf == 2 && g_atlas_made[c]) continue;
            p_glTexSubImage2D(GL_TEXTURE_2D, 0, cx, cy, cw, ch, GL_RED, GL_UNSIGNED_BYTE, lp);
            g_atlas_made[c] = 1; drawn = 1;
        }
    }
    for (int i = 0; i < n; i++) {
        TxInst* in = tx_inst_at(g_tx_list[eng][i]);
        int c = txg_cell(in->font, in->index), cx = 0, cy = 0, cw = 0, ch = 0;
        if (c >= 0) txg_cell_rect(c, &cx, &cy, &cw, &ch);
        if (c >= 0 && !g_atlas_made[c] && txg_render(in->font, in->index, cell)) {
            g_atlas_made[c] = 1; drawn = 1;
            p_glTexSubImage2D(GL_TEXTURE_2D, 0, cx, cy, cw, ch, GL_RED, GL_UNSIGNED_BYTE, cell);
        }
        if (lang_hidden(g_tx_list[eng][i])) { int w2, h2; txg_cell_rect(txg_cell(2, LANG_EMPTY_CELL), &cx, &cy, &w2, &h2); }
        inst[i * 4] = in->ox[eng]; inst[i * 4 + 1] = in->oy[eng]; inst[i * 4 + 2] = cx | cy << 16; inst[i * 4 + 3] = (int32_t)(in->ink[eng] & 0xFFFFFF);
    }
    if (drawn) p_glGenerateMipmap(GL_TEXTURE_2D);
    p_glBindTexture(GL_TEXTURE_2D, tex_tx_inst);
    p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, eng, n, 1, GL_RGBA_INTEGER, GL_INT, inst);
    gl_fast_upload_rgb_now(tex_tx_notext[eng], g_tx_notext[eng]);
    p_glBindTexture(GL_TEXTURE_2D, tex_tx_slot[eng]);
    p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, g_tx_slot[eng]);
    return 1;
}

static void gl_fast_unbind_int_units(void) {
    for (int i = 0; i < 5; i++) {
        p_glActiveTexture(GL_TEXTURE0 + (GLenum)(int[]){ 2, 5, 6, 8, 9 }[i]);
        p_glBindTexture(GL_TEXTURE_2D, 0);
    }
    p_glActiveTexture(GL_TEXTURE0);
}

static void gl_fast_clear_half(int top) {
    p_glEnable(GL_SCISSOR_TEST);
    p_glScissor(0, top ? g_fb_h : 0, g_fb3_w, g_fb_h);
    p_glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    p_glClear(GL_COLOR_BUFFER_BIT);
    p_glDisable(GL_SCISSOR_TEST);
}

static void gl_fast_compose_eng1(int a_on_top, int lcd_on, int mark_synced) {
    int top = !a_on_top;
    if (!lcd_on) {
        p_glBindFramebuffer(GL_FRAMEBUFFER, final_fbo);
        p_glViewport(0, 0, g_fb3_w, g_fb_h * 2);
        p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
        gl_fast_clear_half(top);
        p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
        if (mark_synced) gl_same_mark_eng1_final(a_on_top, lcd_on, g_fb3_w, g_fb_h, g_wside, g_hd_text);
        return;
    }
    int hd1 = gl_fast_hd_upload(1, GL_SAME_HD1);
    if (!gl_same_tex(GL_SAME_COL1)) gl_fast_upload_rgb_now(tex_col[1], g_engine_out[1]);
    if (mark_synced) gl_same_mark_uploaded(1);

    float W = (float)(256 + 2 * g_wside);
    p_glBindFramebuffer(GL_FRAMEBUFFER, final_fbo);
    p_glViewport(0, 0, g_fb3_w, g_fb_h * 2);
    p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
    if (g_wside > 0) gl_fast_clear_half(top);

    p_glUseProgram(prog_comp);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_col"), 0);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_c2"), 1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_info"), 2);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_3d"), 3);
    p_glUniform1f(gl_fast_uloc(prog_comp, "u_wtot"), W);
    p_glUniform1f(gl_fast_uloc(prog_comp, "u_wside"), (float)g_wside);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_bars"), 0);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_shift"), 0);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_move"), 8);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_layer"), 9);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_split"), 0);
    p_glUniform4f(gl_fast_uloc(prog_comp, "u_uv"), 0, 0, 1, 1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_notext"), 4);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_slot"), 5);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_inst"), 6);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_atlas"), 7);
    p_glActiveTexture(GL_TEXTURE0); p_glBindTexture(GL_TEXTURE_2D, tex_col[1]);
    p_glActiveTexture(GL_TEXTURE1); p_glBindTexture(GL_TEXTURE_2D, tex_c2);
    p_glActiveTexture(GL_TEXTURE2); p_glBindTexture(GL_TEXTURE_2D, tex_info);
    p_glActiveTexture(GL_TEXTURE3); p_glBindTexture(GL_TEXTURE_2D, white_tex);
    p_glActiveTexture(GL_TEXTURE4); p_glBindTexture(GL_TEXTURE_2D, tex_tx_notext[1]);
    p_glActiveTexture(GL_TEXTURE5); p_glBindTexture(GL_TEXTURE_2D, tex_tx_slot[1]);
    p_glActiveTexture(GL_TEXTURE6); p_glBindTexture(GL_TEXTURE_2D, tex_tx_inst);
    p_glActiveTexture(GL_TEXTURE7); p_glBindTexture(GL_TEXTURE_2D, tex_atlas);
    p_glActiveTexture(GL_TEXTURE8); p_glBindTexture(GL_TEXTURE_2D, tex_move);
    p_glActiveTexture(GL_TEXTURE9); p_glBindTexture(GL_TEXTURE_2D, tex_layer);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_hd"), hd1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_eng"), 1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_has3d"), 0);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_wide"), 0);
    p_glUniform4f(gl_fast_uloc(prog_comp, "u_rect"), -1.0f + 2.0f * (float)g_wside / W, top ? 0.0f : -1.0f, 2.0f * 256.0f / W, 1.0f);
    p_glBindVertexArray(vao_quad);
    p_glDrawArrays(GL_TRIANGLES, 0, 6);
    gl_fast_unbind_int_units();
    p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (mark_synced) gl_same_mark_eng1_final(a_on_top, lcd_on, g_fb3_w, g_fb_h, g_wside, g_hd_text);
}

/* Copy g_fb[g_fb_shown].post into engine 0's half of final_fbo when a consumer needs final_tex. */
static void gl_fast_materialize_direct(void) {
    if (!g_direct_3d || g_fb_shown < 0 || !g_fb[g_fb_shown].valid) { g_direct_3d = 0; return; }
    p_glBindFramebuffer(GL_FRAMEBUFFER, final_fbo);
    p_glViewport(0, 0, g_fb3_w, g_fb_h * 2);
    p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
    p_glUseProgram(prog_copy);
    p_glActiveTexture(GL_TEXTURE0); p_glBindTexture(GL_TEXTURE_2D, g_fb[g_fb_shown].post); p_glBindSampler(0, 0);
    p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    p_glUniform1i(gl_fast_uloc(prog_copy, "u_src"), 0);
    p_glUniform4f(gl_fast_uloc(prog_copy, "u_rect"), -1.0f, g_a_on_top ? 0.0f : -1.0f, 2.0f, 1.0f);
    p_glUniform4f(gl_fast_uloc(prog_copy, "u_uv"), 0, 0, 1, 1);
    p_glBindVertexArray(vao_quad);
    p_glDrawArrays(GL_TRIANGLES, 0, 6);
    p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
    g_direct_3d = 0;
}

static int gl_fast_compose(int a_on_top, int lcd_on) {
    /* Only run browser fast-compose when gl_same is active and not in check mode
     * (desktop SDL and DQIX_GLSAME_CHECK=1 run upstream's full compositor). */
    g_last_lcd_on = lcd_on;
    if (!gl_same_is_on() || gl_same_checking()) { g_direct_3d = 0; g_composed_mask = 3; return 0; }
    int has3d = g_comp_has3d && g_fb_shown >= 0 && g_fb[g_fb_shown].valid;
    int want = gl_same_want();
    if (gl_same_compose((const int[]){ g_fb_shown, has3d, g_hd_text, a_on_top, lcd_on, g_fb3_w, g_fb_h, g_wside, g_gl_bars, g_ui_shift, g_ui_battle, g_ui_hold2 }, 12)) {
        if (!gl_same_eng1_ready()) g_composed_mask &= ~2;
        return 1;
    }

    g_compose_gen++;
    g_a_on_top = a_on_top;
    if (!lcd_on) {
        g_direct_3d = 0;
        gl_same_forget_uploads(3);
        p_glBindFramebuffer(GL_FRAMEBUFFER, final_fbo);
        p_glViewport(0, 0, g_fb3_w, g_fb_h * 2);
        p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
        p_glClearColor(0, 0, 0, 1); p_glClear(GL_COLOR_BUFFER_BIT);
        g_wide_shown = -1; g_ui_ran = 0; g_ui_bg2d = 0; g_ui_area = 0;
        p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
        g_composed_mask = 3;
        gl_same_mark_eng1_final(a_on_top, lcd_on, g_fb3_w, g_fb_h, g_wside, g_hd_text);
        return 1;
    }

    int direct0 = has3d && g_fb[g_fb_shown].opaque && g_wside > 0 && !g_gl_bars && !g_tx_n[0] && gpu2d_cache_pure3d();
    if (direct0) {
        g_direct_3d = 1;
        gl_same_forget_uploads(1);
        g_wide_shown = a_on_top ? 0 : 1;
        g_ui_ran = 1;
        g_ui_bg2d = g_ui_area = g_ui_flat2d = g_ui_dialogue2d = g_ui_split = 0;
        g_ui_all3d = 1;
        g_ui_shift_now = g_ui_shift;
        memset(g_move, 0, sizeof g_move);
        g_composed_mask = 1;
        if (want & 2) {
            if (!gl_same_tex(GL_SAME_ENG1_FINAL)) gl_fast_compose_eng1(a_on_top, lcd_on, 1);
            g_composed_mask = 3;
        }
        return 1;
    }

    g_direct_3d = 0;
    int hd0 = gl_fast_hd_upload(0, GL_SAME_HD0);
    if (!gl_same_tex(GL_SAME_COL0)) gl_fast_upload_rgb_now(tex_col[0], g_engine_out[0]);
    if (has3d) {
        if (!gl_same_tex(GL_SAME_C2)) gl_fast_upload_rgb_now(tex_c2, g_comp_c2);
        if (!gl_same_tex(GL_SAME_INFO)) {
            p_glBindTexture(GL_TEXTURE_2D, tex_info);
            p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RGBA_INTEGER, GL_UNSIGNED_BYTE, g_comp_info);
        }
    }
    gl_same_mark_uploaded(0);

    int draw1 = (want & 2) && !gl_same_tex(GL_SAME_ENG1_FINAL);
    int hd1 = 0;
    if (draw1) {
        hd1 = gl_fast_hd_upload(1, GL_SAME_HD1);
        if (!gl_same_tex(GL_SAME_COL1)) gl_fast_upload_rgb_now(tex_col[1], g_engine_out[1]);
        gl_same_mark_uploaded(1);
    }

    p_glBindFramebuffer(GL_FRAMEBUFFER, final_fbo);
    p_glViewport(0, 0, g_fb3_w, g_fb_h * 2);
    p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
    int wide0 = has3d && g_wside > 0;
    if (!wide0 && g_wside > 0) gl_fast_clear_half(a_on_top);
    if (draw1 && g_wside > 0) gl_fast_clear_half(!a_on_top);

    g_wide_shown = -1; g_ui_ran = 0;
    float W = (float)(256 + 2 * g_wside);
    p_glUseProgram(prog_comp);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_col"), 0);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_c2"), 1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_info"), 2);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_3d"), 3);
    GLint loc_rect = gl_fast_uloc(prog_comp, "u_rect"), loc_has3d = gl_fast_uloc(prog_comp, "u_has3d");
    GLint loc_wide = gl_fast_uloc(prog_comp, "u_wide");
    p_glUniform1f(gl_fast_uloc(prog_comp, "u_wtot"), W);
    p_glUniform1f(gl_fast_uloc(prog_comp, "u_wside"), (float)g_wside);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_bars"), g_gl_bars);
    {
        g_ui_ran = wide0;
        int sh = g_ui_ran ? ui_classify() : 0;
        if (!wide0) { g_ui_bg2d = 0; g_ui_area = 0; g_ui_all3d = 0; g_ui_flat2d = 0; memset(g_move, 0, sizeof g_move); }
        p_glUniform1i(gl_fast_uloc(prog_comp, "u_shift"), sh);
        p_glUniform1i(gl_fast_uloc(prog_comp, "u_move"), 8);
        p_glActiveTexture(GL_TEXTURE8); p_glBindTexture(GL_TEXTURE_2D, tex_move);
        p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 32, 24, GL_RED_INTEGER, GL_UNSIGNED_BYTE, g_move);
        p_glUniform1i(gl_fast_uloc(prog_comp, "u_layer"), 9);
        p_glUniform1i(gl_fast_uloc(prog_comp, "u_split"), g_ui_split);
        {
            p_glActiveTexture(GL_TEXTURE9); p_glBindTexture(GL_TEXTURE_2D, tex_layer);
            if (sh) p_glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 192, GL_RED_INTEGER, GL_UNSIGNED_BYTE, g_comp_layer);
        }
        p_glActiveTexture(GL_TEXTURE0);
    }
    p_glUniform4f(gl_fast_uloc(prog_comp, "u_uv"), 0, 0, 1, 1);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_notext"), 4);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_slot"), 5);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_inst"), 6);
    p_glUniform1i(gl_fast_uloc(prog_comp, "u_atlas"), 7);
    GLint loc_hd = gl_fast_uloc(prog_comp, "u_hd"), loc_eng = gl_fast_uloc(prog_comp, "u_eng");
    p_glActiveTexture(GL_TEXTURE6); p_glBindTexture(GL_TEXTURE_2D, tex_tx_inst);
    p_glActiveTexture(GL_TEXTURE7); p_glBindTexture(GL_TEXTURE_2D, tex_atlas);
    p_glBindVertexArray(vao_quad);

    /* Engine 0 */
    {
        int top = a_on_top;
        p_glActiveTexture(GL_TEXTURE0); p_glBindTexture(GL_TEXTURE_2D, tex_col[0]);
        p_glActiveTexture(GL_TEXTURE1); p_glBindTexture(GL_TEXTURE_2D, tex_c2);
        p_glActiveTexture(GL_TEXTURE2); p_glBindTexture(GL_TEXTURE_2D, tex_info);
        p_glActiveTexture(GL_TEXTURE3); p_glBindTexture(GL_TEXTURE_2D, has3d ? g_fb[g_fb_shown].post : white_tex);
        p_glActiveTexture(GL_TEXTURE4); p_glBindTexture(GL_TEXTURE_2D, tex_tx_notext[0]);
        p_glActiveTexture(GL_TEXTURE5); p_glBindTexture(GL_TEXTURE_2D, tex_tx_slot[0]);
        p_glUniform1i(loc_hd, hd0); p_glUniform1i(loc_eng, 0);
        p_glUniform1i(loc_has3d, has3d);
        p_glUniform1i(loc_wide, wide0);
        if (wide0) g_wide_shown = top ? 0 : 1;
        if (wide0) p_glUniform4f(loc_rect, -1.0f, top ? 0.0f : -1.0f, 2.0f, 1.0f);
        else p_glUniform4f(loc_rect, -1.0f + 2.0f * (float)g_wside / W, top ? 0.0f : -1.0f, 2.0f * 256.0f / W, 1.0f);
        p_glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    /* Engine 1 (only when wanted and changed) */
    if (draw1) {
        int top = !a_on_top;
        p_glActiveTexture(GL_TEXTURE0); p_glBindTexture(GL_TEXTURE_2D, tex_col[1]);
        p_glActiveTexture(GL_TEXTURE4); p_glBindTexture(GL_TEXTURE_2D, tex_tx_notext[1]);
        p_glActiveTexture(GL_TEXTURE5); p_glBindTexture(GL_TEXTURE_2D, tex_tx_slot[1]);
        p_glUniform1i(loc_hd, hd1); p_glUniform1i(loc_eng, 1);
        p_glUniform1i(loc_has3d, 0);
        p_glUniform1i(loc_wide, 0);
        p_glUniform4f(loc_rect, -1.0f + 2.0f * (float)g_wside / W, top ? 0.0f : -1.0f, 2.0f * 256.0f / W, 1.0f);
        p_glDrawArrays(GL_TRIANGLES, 0, 6);
        gl_same_mark_eng1_final(a_on_top, lcd_on, g_fb3_w, g_fb_h, g_wside, g_hd_text);
    }
    gl_fast_unbind_int_units();
    p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
    g_composed_mask = (want & 2) ? 3 : 1;
    return 1;
}

static int gl_fast_can_plain(const GlPresent* v, int minify, int ghost) {
    if (!prog_screen_plain || v->held || v->lcd || v->shell || v->fill_on ||
        v->bd_alpha > 0.0f || v->bd_white > 0.0f || minify || ghost ||
        v->bclip[1] > 0.0f || v->win_w <= 0 || v->win_h <= 0)
        return 0;
    int has_top = v->top[2] > 0.0f && v->top[3] > 0.0f;
    int has_bot = v->bot[2] > 0.0f && v->bot[3] > 0.0f;
    if (has_top && has_bot && v->alpha > 0.0f && v->alpha < 0.999f) return 0;
    return 1;
}

static void gl_fast_ensure_present(const GlPresent* v, int a_on_top, int lcd_on) {
    if (!gl_same_is_on() || gl_same_checking()) return;
    int need = 0, piece_eng0 = 0;
    if (v->fill_on || (v->lcd && v->ghost)) need = 3;
    if (!v->held) {
        if (v->top[2] > 0.0f && v->top[3] > 0.0f) need |= a_on_top ? 1 : 2;
        if (v->bot[2] > 0.0f && v->bot[3] > 0.0f) need |= a_on_top ? 2 : 1;
    }
    for (int i = 0; i < v->npiece && i < GL_MAX_PIECES; i++) {
        const float* q = v->piece[i];
        if (q[2] <= 0.0f || q[3] <= 0.0f) continue;
        int e = (q[4] < 0.5f) == (a_on_top != 0) ? 0 : 1;
        need |= 1 << e;
        if (e == 0) piece_eng0 = 1;
    }
    if ((need & 2) && !(g_composed_mask & 2)) {
        gl_fast_compose_eng1(a_on_top, lcd_on, 0);
        g_composed_mask |= 2;
        gl_same_need_present();
    }
    if (g_direct_3d) {
        float px_top = v->topx[1] > 0.0f ? v->sc * v->top[2] / (v->topx[1] * (float)g_scale) : 0.0f;
        float px_bot = v->botx[1] > 0.0f ? v->sc * v->bot[2] / (v->botx[1] * (float)g_scale) : 0.0f;
        int minify = (px_top > px_bot ? px_top : px_bot) < 0.99f;
        int ghost = v->lcd && v->ghost;
        if (piece_eng0 || !gl_fast_can_plain(v, minify, ghost)) {
            gl_fast_materialize_direct();
        }
    }
}

static int gl_fast_present_plain(const GlPresent* v, int minify, int ghost) {
    if (!gl_fast_can_plain(v, minify, ghost)) return 0;
    int has_top = v->top[2] > 0.0f && v->top[3] > 0.0f;
    int has_bot = v->bot[2] > 0.0f && v->bot[3] > 0.0f;

    float texw = (float)(256 + 2 * g_wside);
    float W = (float)v->win_w, H = (float)v->win_h;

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
    p_glUniform1f(gl_fast_uloc(P, "u_mul"), 1.0f - v->dim);
    p_glBindVertexArray(vao_quad);

    int order[2] = { v->front ? 0 : 1, v->front ? 1 : 0 };
    for (int k = 0; k < 2; k++) {
        int bot = order[k];
        const float* r = bot ? v->bot : v->top;
        const float* tx = bot ? v->botx : v->topx;
        if (r[2] <= 0.0f || r[3] <= 0.0f) continue;

        int is_eng0 = (bot == 0) == (g_a_on_top != 0);
        int direct = g_direct_3d && is_eng0 && g_fb_shown >= 0 && g_fb[g_fb_shown].valid;
        float tsz_x = (float)g_fb3_w;
        float tsz_y = direct ? (float)g_fb_h : (float)(g_fb_h * 2);
        float inv_x = 1.0f / tsz_x, inv_y = 1.0f / tsz_y;

        p_glActiveTexture(GL_TEXTURE0);
        p_glBindTexture(GL_TEXTURE_2D, direct ? g_fb[g_fb_shown].post : final_tex);
        p_glBindSampler(0, 0);
        p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        float x0 = v->ox + r[0] * v->sc, y1 = v->oy + (r[1] + r[3]) * v->sc;
        float rw = r[2] * v->sc, rh = r[3] * v->sc;
        p_glUniform4f(gl_fast_uloc(P, "u_rect"), x0 / W * 2.0f - 1.0f, 1.0f - y1 / H * 2.0f, rw / W * 2.0f, rh / H * 2.0f);
        float u0 = tx[0] / texw, uw = tx[1] / texw;
        float v0 = direct ? 0.0f : (bot ? 0.0f : 0.5f);
        float vh = direct ? 1.0f : 0.5f;
        p_glUniform4f(gl_fast_uloc(P, "u_uv"), u0, v0, uw, vh);
        p_glUniform2f(gl_fast_uloc(P, "u_tsz"), tsz_x, tsz_y);
        p_glUniform2f(gl_fast_uloc(P, "u_inv_tsz"), inv_x, inv_y);
        float duv_x = tx[1] / (r[2] * v->sc * texw);
        float duv_y = vh / (r[3] * v->sc);
        float sx = 1.0f / fmaxf(duv_x * tsz_x, 1e-4f);
        float sy = 1.0f / fmaxf(duv_y * tsz_y, 1e-4f);
        p_glUniform2f(gl_fast_uloc(P, "u_sharp"), sx, sy);
        p_glUniform2f(gl_fast_uloc(P, "u_lo"), u0 + 0.5f * inv_x, v0 + 0.5f * inv_y);
        p_glUniform2f(gl_fast_uloc(P, "u_hi"), u0 + uw - 0.5f * inv_x, v0 + vh - 0.5f * inv_y);
        p_glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    return 1;
}

static int gl_fast_hold(void) {
    if (!gl_same_is_on() || gl_same_checking()) return 0;
    if (held_tex && held_w == g_fb3_w && held_h == g_fb_h * 2 && g_hold_gen == g_compose_gen) return 1;
    g_hold_gen = g_compose_gen;
    if (!g_direct_3d || g_fb_shown < 0 || !g_fb[g_fb_shown].valid) return 0;
    if (held_w != g_fb3_w || held_h != g_fb_h * 2) {
        if (held_tex) { p_glDeleteTextures(1, &held_tex); p_glDeleteFramebuffers(1, &held_fbo); }
        held_tex = new_tex(GL_RGBA8, g_fb3_w, g_fb_h * 2, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR);
        p_glGenFramebuffers(1, &held_fbo);
        p_glBindFramebuffer(GL_FRAMEBUFFER, held_fbo);
        p_glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, held_tex, 0);
        held_w = g_fb3_w; held_h = g_fb_h * 2;
    }
    p_glBindFramebuffer(GL_FRAMEBUFFER, held_fbo);
    p_glViewport(0, 0, held_w, held_h);
    p_glDisable(GL_DEPTH_TEST); p_glDisable(GL_BLEND);
    p_glUseProgram(prog_copy);
    p_glActiveTexture(GL_TEXTURE0); p_glBindTexture(GL_TEXTURE_2D, g_fb[g_fb_shown].post); p_glBindSampler(0, 0);
    p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    p_glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    p_glUniform1i(gl_fast_uloc(prog_copy, "u_src"), 0);
    p_glUniform4f(gl_fast_uloc(prog_copy, "u_rect"), -1.0f, g_a_on_top ? 0.0f : -1.0f, 2.0f, 1.0f);
    p_glUniform4f(gl_fast_uloc(prog_copy, "u_uv"), 0, 0, 1, 1);
    p_glBindVertexArray(vao_quad);
    p_glDrawArrays(GL_TRIANGLES, 0, 6);
    p_glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return 1;
}

static int gl_fast_pieces_need_mip(const GlPresent* v) {
    for (int i = 0; i < v->npiece && i < GL_MAX_PIECES; i++) {
        const float* q = v->piece[i];
        if (q[2] <= 0.0f || q[3] <= 0.0f) continue;
        if (q[2] * v->sc < q[7] * (float)g_scale * 0.99f || q[3] * v->sc < q[8] * (float)g_scale * 0.99f) return 1;
    }
    return 0;
}
