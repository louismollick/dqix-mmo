#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Resource/FontGlyphTable.h"

// USA: FindGlyphForFontSize_02042a50
extern "C" ARM char* FindGlyphForFontSize_02042a50(int fontSize, const char* character) {
    if (character == NULL) return NULL;
    char* var0 = FindFontSetGlyph_020429e4(GetFontSetForFontSize_020429bc(fontSize),
        reinterpret_cast<const unsigned char*>(character));
    if (var0 != NULL) return var0;
    return FindFontSetGlyph_020429e4(
        static_cast<Struct_0203bebc*>(GetLoadedFontSetForSize_02094b44(GetFontLoader_02094a00(), fontSize)),
        reinterpret_cast<const unsigned char*>(character));
}

