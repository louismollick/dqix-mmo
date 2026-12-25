#include <globaldefs.h>
#if defined(jpn)
extern "C" int func_02069430(void*, unsigned short);
extern "C" int func_02069444(void*, unsigned short);
extern "C" int func_020694a0(void*, unsigned short);
extern "C" void func_0206cb14(void*, int, unsigned short);
#endif

struct Struct_0204500c_4;
extern "C" void ReleaseMessageTextGlyph_0206b198(struct Struct_0204500c_4* window, unsigned short code);
extern "C" ARM bool IsControlCode_02044494(void* window, void* text);
extern "C" int GetControlCodeParamCount_02044420(void* arg0, void* arg1);

#if defined(jpn)
struct MessageWindow_0206b104 {
 char unknown_0_[0x18]; unsigned short* pGlyphCodes_4c_; int unknown_1c_; int unknown_20_; int unknown_24_;
 char unknown_28_[0x10]; int glyphCodeCount_6c_; int textCodeCount_70_; union { int firstShownCodeIndex_74_; int unknown_88_; }; int typingPosition_78_;
};
#else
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

#endif
// USA: ReleaseMessageTextGlyphs_0206b104
extern "C" ARM void ReleaseMessageTextGlyphs_0206b104(struct MessageWindow_0206b104* window) {
#if defined(jpn)
    if ((window->unknown_20_ == 0) | (window->unknown_24_ == 0)) return;
#else
    if (window->unknown_54_ == 0 || window->unknown_58_ == 0) return;
#endif
    if (window->glyphCodeCount_6c_ == 0) return;
    unsigned short* code;
    unsigned int i = window->unknown_88_;
    for (; i < window->glyphCodeCount_6c_; i++) {
        code = window->pGlyphCodes_4c_ + i;
        #if defined(jpn)
        if (func_02069430(window, *code)) {
#else
        if (IsControlCode_02044494(window, code)) {
#endif
            #if defined(jpn)
            i += func_02069444(window, *code);
#else
            i += GetControlCodeParamCount_02044420(window, code);
#endif
        } else {
#if defined(jpn)
            func_0206cb14(window, 12, *code);
            func_0206cb14(window, 6, *code);
#else
            ReleaseMessageTextGlyph_0206b198((struct Struct_0204500c_4*)window, *code);
#endif
        }
    }
    window->glyphCodeCount_6c_ = 0;
    window->textCodeCount_70_ = 0;
    window->firstShownCodeIndex_74_ = 0;
    window->typingPosition_78_ = 0;
}
