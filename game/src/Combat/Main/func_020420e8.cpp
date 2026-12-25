#include <globaldefs.h>
#include "Resource/MessageGlyphSlot.h"
#include "Graphics/GlyphMetrics.h"

extern int gFontDefaultWidths_020e7a94[];
extern "C" int FindFontGlyphIndex_020424e4(int, int);
extern "C" FontGlyph_020420e8* GetFontGlyph_020425b4(int glyphIndex, int font);
extern "C" int GetFontKerning_020425e4(int previousGlyphIndex, int glyphIndex, int font);


// USA: func_020420e8
extern "C" ARM int func_020420e8(char* arg0, int arg1) {
    if (arg0 == 0) return 0;
    int var0 = gFontDefaultWidths_020e7a94[arg1] & 0xff;
    int var1 = 0xff;
    int var2 = var1;
    int var3;
    int var4 = 0;
    for (;;) {
        if (*arg0 == 0) break;
        int var5 = var0 + 1;
        int var6 = FindFontGlyphIndex_020424e4((int)arg0, arg1);
        if (var6 < 0) {
            var2 = var1;
            arg0++;
        } else {
            var3 = var6 & 0xff;
            FontGlyph_020420e8* var7 = GetFontGlyph_020425b4(var6, arg1);
            int var8 = GetFontKerning_020425e4(var2, var3, arg1);
            var2 = var3;
            var5 = (var7->width_4_ + 1) + var8;
            arg0 = arg0 + var7->codeLength_5_0_;
        }
        var4 += var5;
    }
    return var4 - 1;
}
