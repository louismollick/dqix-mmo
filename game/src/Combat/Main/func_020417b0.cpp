#include <globaldefs.h>
#include "Resource/MessageGlyphSlot.h"

extern "C" void WriteTexCoords_020419f4(int x, int y);

extern int gMessageGlyphPaletteAddress_021077fc;

struct Struct_020417b0 {
    int unknown_0_;
    int top_4_;
};

static inline void inline_020417b0(int arg0, int arg1, int arg2) {
    *(volatile unsigned int*)0x04000470 = arg0;
    *(volatile unsigned int*)0x04000470 = arg1;
    *(volatile unsigned int*)0x04000470 = arg2;
}

static inline void inline_020417b0_2(int arg0, int arg1, int arg2) {
    *(volatile unsigned int*)0x0400046c = arg0;
    *(volatile unsigned int*)0x0400046c = arg1;
    *(volatile unsigned int*)0x0400046c = arg2;
}

static inline void inline_020417b0_3(unsigned short arg0, unsigned short arg1, unsigned short arg2) {
    *(volatile unsigned int*)0x0400048c = (unsigned short)arg0 | ((unsigned short)arg1 << 16);
    *(volatile unsigned int*)0x0400048c = (unsigned short)arg2;
}

// USA: DrawGlyphQuad_020417b0
extern "C" ARM void DrawGlyphQuad_020417b0(Struct_0204166c* glyphSlot, int textColor, Struct_020417b0* textBounds, int textAlpha) {
    if (glyphSlot->bitmapIndex_8_ < 0) return;
    if (glyphSlot->isUploadPending_16_0_) return;
    if (textAlpha == 0) return;

    *(volatile unsigned int*)0x04000444 = 0;
#if defined(jpn)
    inline_020417b0(glyphSlot->x_c_ << 12, glyphSlot->y_10_ << 12, (glyphSlot->z_14_ + 0x400) << 12);
#else
    inline_020417b0(glyphSlot->x_c_ << 12, glyphSlot->y_10_ << 12, ((short)glyphSlot->z_14_ + 0x400) << 12);
#endif
    inline_020417b0_2(0x1000, 0x1000, 0x1000);

    *(volatile unsigned int*)0x04000444 = 0;
    inline_020417b0(0, 0x10000, 0);
    inline_020417b0_2(0x1000, -0x1000, 0x1000);

    *(volatile unsigned int*)0x04000444 = 0;
    *(volatile unsigned int*)0x040004c0 = 0x7fffffff;
    *(volatile unsigned int*)0x040004c4 = 0x4210;
    *(volatile unsigned int*)0x040004a8 = 0x6c900000u | (glyphSlot->textureVRAMOffset_4_ >> 3);
    *(volatile unsigned int*)0x040004ac = (unsigned int)gMessageGlyphPaletteAddress_021077fc >> 4;
    *(volatile unsigned int*)0x040004a4 = 0x3e0000c0 | (textAlpha << 16);
    inline_020417b0_2(0x10000, 0x10000, 0x1000);

    *(volatile unsigned int*)0x04000500 = 1;
    *(volatile unsigned int*)0x04000480 = textColor;

    int glyphHeight = 16;
    float hiddenFraction = 0.0f;
    int hiddenRowCount = (int)(glyphHeight * hiddenFraction);
    float visibleFraction = 1.0f - hiddenFraction;
    if (textBounds != NULL) {
        if (glyphSlot->y_10_ < textBounds->top_4_) {
            hiddenRowCount += textBounds->top_4_ - glyphSlot->y_10_;
        }
        if (hiddenRowCount > 16) {
            hiddenRowCount = 16;
        }
        visibleFraction = (16.0f - hiddenRowCount) / 16.0f;
    }
    int topTexCoordY = hiddenRowCount << 12;
    WriteTexCoords_020419f4(0, topTexCoordY);
    inline_020417b0_3(0, (int)(4096.0f * visibleFraction), 0);
    WriteTexCoords_020419f4(0x10000, topTexCoordY);
    inline_020417b0_3(0x1000, (int)(4096.0f * visibleFraction), 0);
    WriteTexCoords_020419f4(0x10000, 0x10000);
    inline_020417b0_3(0x1000, 0, 0);
    WriteTexCoords_020419f4(0, 0x10000);
    inline_020417b0_3(0, 0, 0);

    *(volatile unsigned int*)0x04000504 = 0;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
    *(volatile unsigned int*)0x04000448 = 1;
}
