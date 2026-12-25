#include <globaldefs.h>
#include <std_library_functions.h>

struct Struct_0206b37c {
    char unknown_0_[0x19dc];
    unsigned char font_19dc_;
};

struct FontGlyph_0204254c {
    int unknown_0_;
    signed char width_4_;
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};

extern "C" int GetFontDefaultWidth_02042648(int);
extern "C" bool IsControlCode_02044494(void*, void*);
extern "C" int GetControlCodeParamCount_02044420(void*, void*);
extern "C" int GetFontKerning_020425e4(int, int, int);
extern "C" FontGlyph_0204254c* FindFontGlyph_0204254c(int, int);
extern "C" int FindFontGlyphIndex_020424e4(int, int);
extern "C" int IsLineEndCode_02067ad8(int, void*);

// USA: GetMessageLineWidth_0206b37c
extern "C" ARM int GetMessageLineWidth_0206b37c(Struct_0206b37c* window, char* text) {
    if (!text) return 0;
    unsigned char defaultWidth = GetFontDefaultWidth_02042648(window->font_19dc_);
    int glyphIndex = 0xff;
    unsigned char previousGlyphIndex = glyphIndex;
    int paramCount;
    int codeLength;
    int width = 0;
    unsigned short code;
    short parameter;
    while (!IsLineEndCode_02067ad8((int)window, text)) {
        memcpy(&code, text, 2);
        if (IsControlCode_02044494(window, &code)) {
            paramCount = GetControlCodeParamCount_02044420(window, &code);
            switch (code) {
            case 0xff19:
                previousGlyphIndex = 0xff;
                width += GetFontKerning_020425e4(previousGlyphIndex, glyphIndex, window->font_19dc_);
                break;
            case 0xff20:
                previousGlyphIndex = 0xff;
                memcpy(&parameter, text + 2, 2);
                if (width < parameter) width = parameter;
                break;
            case 0xff23:
                previousGlyphIndex = 0xff;
                memcpy(&parameter, text + 2, 2);
                width += parameter;
                break;
            }
            text = text + 2 + paramCount * 2;
        } else {
            codeLength = 1;
            int glyphWidth = defaultWidth;
            FontGlyph_0204254c* glyph = FindFontGlyph_0204254c((int)text, window->font_19dc_);
            if (glyph) {
                glyphIndex = (unsigned char)FindFontGlyphIndex_020424e4((int)text, window->font_19dc_);
                width += GetFontKerning_020425e4(previousGlyphIndex, glyphIndex, window->font_19dc_);
                previousGlyphIndex = glyphIndex;
                glyphIndex = 0xff;
                codeLength = glyph->codeLength_5_0_;
                glyphWidth = glyph->width_4_;
            }
            width += glyphWidth + 1;
            text += codeLength;
        }
    }
    return width;
}
