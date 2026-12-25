#include <globaldefs.h>

struct Struct_0204500c_4;
extern "C" void ReleaseMessageTextGlyph_0206b198(struct Struct_0204500c_4* window, unsigned short code);
extern "C" ARM bool IsControlCode_02044494(void* window, void* text);
extern "C" int GetControlCodeParamCount_02044420(void* arg0, void* arg1);

struct MessageWindow_0206b104 {
    char unknown_0_[0x4c];
    unsigned short* pGlyphCodes_4c_;
    char unknown_50_[0x54 - 0x50];
    int unknown_54_;
    int unknown_58_;
    char unknown_5c_[0x6c - 0x5c];
    int glyphCodeCount_6c_;
    int textCodeCount_70_;
    int firstShownCodeIndex_74_;
    int typingPosition_78_;
    char unknown_7c_[0x88 - 0x7c];
    int unknown_88_;
};

// USA: ReleaseMessageTextGlyphs_0206b104
extern "C" ARM void ReleaseMessageTextGlyphs_0206b104(struct MessageWindow_0206b104* window) {
    if (window->unknown_54_ == 0 || window->unknown_58_ == 0) return;
    if (window->glyphCodeCount_6c_ == 0) return;
    unsigned short* code;
    unsigned int i = window->unknown_88_;
    for (; i < window->glyphCodeCount_6c_; i++) {
        code = window->pGlyphCodes_4c_ + i;
        if (IsControlCode_02044494(window, code)) {
            i += GetControlCodeParamCount_02044420(window, code);
        } else {
            ReleaseMessageTextGlyph_0206b198((struct Struct_0204500c_4*)window, *code);
        }
    }
    window->glyphCodeCount_6c_ = 0;
    window->textCodeCount_70_ = 0;
    window->firstShownCodeIndex_74_ = 0;
    window->typingPosition_78_ = 0;
}
