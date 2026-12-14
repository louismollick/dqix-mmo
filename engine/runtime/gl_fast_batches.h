/* State-deduplicated 3D batch draw loop for gl_render.c.
 * Avoids ~12 redundant WebGL state calls per consecutive opaque batch. */
#pragma once

static int gl_fast_render_batches(int nb, int blend_on, GLint loc_texsize, GLint loc_sharpa, GLint loc_softa, GLint loc_part) {
    if (gl_same_checking()) return 0;
    int in_mask = 0;
    GLuint cur_tex = 0, cur_samp = 0, cur_tex5 = 0, cur_samp5 = 0;
    int cur_softa = -1, cur_sharpa = -1, cur_dfunc = -1, cur_dmask = -1, cur_opaque = 0;
    float cur_tw = -1.0f, cur_th = -1.0f;
    for (int i = 0; i < nb; i++) {
        Batch* b = &g_batches[i];
        if (b->tex != cur_tex) { p_glBindTexture(GL_TEXTURE_2D, b->tex); cur_tex = b->tex; }
        int softa = !b->alpha1 && g_gl_soft_alpha && g_scale >= 2 && b->sampler < 9;
        GLuint samp = (softa ? samplers_soft : samplers)[b->sampler];
        if (samp != cur_samp) { p_glBindSampler(0, samp); cur_samp = samp; }
        if (softa != cur_softa) { p_glUniform1i(loc_softa, softa); cur_softa = softa; }
        if (softa && (b->tex != cur_tex5 || samplers[b->sampler] != cur_samp5)) {
            p_glActiveTexture(GL_TEXTURE5); p_glBindTexture(GL_TEXTURE_2D, b->tex); p_glBindSampler(5, samplers[b->sampler]); p_glActiveTexture(GL_TEXTURE0);
            cur_tex5 = b->tex; cur_samp5 = samplers[b->sampler];
        }
        if (b->tw != cur_tw || b->th != cur_th) { p_glUniform2f(loc_texsize, b->tw, b->th); cur_tw = b->tw; cur_th = b->th; }
        int sharpa = (g_smooth || b->hd) && b->alpha1;
        if (sharpa != cur_sharpa) { p_glUniform1i(loc_sharpa, sharpa); cur_sharpa = sharpa; }
        int dfunc = b->depth_eq ? GL_EQUAL : GL_LESS;
        if (dfunc != cur_dfunc) { p_glDepthFunc(dfunc); cur_dfunc = dfunc; }
        int dmask = b->depth_write ? 1 : 0;
        GLenum prim = b->lines ? GL_LINES : GL_TRIANGLES;
        if (b->shadow == 1) {
            cur_opaque = 0; cur_dmask = 0;
            p_glColorMaski(0, 0, 0, 0, 0); p_glColorMaski(1, 0, 0, 0, 0);
            p_glDepthMask(GL_FALSE);
            p_glStencilMask(ST_MASKBIT);
            if (!in_mask) { GLint zero = 0; p_glClearBufferiv(GL_STENCIL, 0, &zero); }
            in_mask = 1;
            p_glStencilFunc(GL_ALWAYS, ST_MASKBIT, ST_MASKBIT);
            p_glStencilOp(GL_KEEP, GL_REPLACE, GL_KEEP);
            p_glDrawArrays(prim, b->first, b->count);
            p_glColorMaski(0, 1, 1, 1, 1);
            continue;
        }
        in_mask = 0;
        if (!b->translucent && !b->shadow) {
            if (dmask != cur_dmask) { p_glDepthMask(dmask ? GL_TRUE : GL_FALSE); cur_dmask = dmask; }
            if (!cur_opaque) {
                p_glDisablei(GL_BLEND, 0);
                p_glColorMaski(1, 1, 1, 1, 1);
                p_glStencilMask(0xFF);
                p_glStencilFunc(GL_ALWAYS, ST_SOLID, 0xFF);
                p_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
                cur_opaque = 1;
            }
            p_glDrawArrays(prim, b->first, b->count);
            continue;
        }
        cur_opaque = 0; cur_dmask = -1;
        if (b->shadow != 2) {
            p_glUniform1i(loc_part, 1);
            p_glDisablei(GL_BLEND, 0);
            p_glColorMaski(1, 1, 1, 1, 1);
            p_glDepthMask(GL_TRUE);
            p_glStencilMask(0xFF);
            p_glStencilFunc(GL_ALWAYS, ST_SOLID, 0xFF);
            p_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
            p_glDrawArrays(prim, b->first, b->count);
            p_glDepthMask(b->depth_write ? GL_TRUE : GL_FALSE);
            p_glUniform1i(loc_part, 2);
        } else p_glDepthMask(b->depth_write ? GL_TRUE : GL_FALSE);
        GLint ref = ST_SOLID | ST_TRANS | (b->pid & ST_ID);
        p_glColorMaski(1, 0, b->fog ? 0 : 1, 0, 0);
        if (b->shadow == 2) {
            if (blend_on) { p_glEnablei(GL_BLEND, 0); p_glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE); p_glBlendEquationSeparate(GL_FUNC_ADD, GL_MAX); }
            else p_glDisablei(GL_BLEND, 0);
            p_glStencilMask(0xFF);
            p_glStencilFunc(GL_EQUAL, ref | ST_MASKBIT, ST_MASKBIT);
            p_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
            p_glDrawArrays(prim, b->first, b->count);
            p_glUniform1i(loc_part, 0);
            continue;
        }
        p_glStencilMask(0xFF);
        p_glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        p_glDisablei(GL_BLEND, 0);
        p_glStencilFunc(GL_GREATER, ref, ST_SOLID);
        p_glDrawArrays(prim, b->first, b->count);
        if (blend_on) {
            p_glEnablei(GL_BLEND, 0);
            p_glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE);
            p_glBlendEquationSeparate(GL_FUNC_ADD, GL_MAX);
        } else {
            p_glEnablei(GL_BLEND, 0);
            p_glBlendFuncSeparate(GL_ONE, GL_ZERO, GL_ONE, GL_ONE);
            p_glBlendEquationSeparate(GL_FUNC_ADD, GL_MAX);
        }
        p_glStencilFunc(GL_NOTEQUAL, ref, ST_SOLID | ST_TRANS | ST_ID);
        p_glDrawArrays(prim, b->first, b->count);
        p_glUniform1i(loc_part, 0);
    }
    return 1;
}
