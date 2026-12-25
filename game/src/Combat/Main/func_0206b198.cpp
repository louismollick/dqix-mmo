#include <globaldefs.h>
#if defined(jpn)
#include "Resource/MessageSystem.h"
extern "C" int func_02069430(void*, unsigned short);
extern "C" void func_02041bbc(Struct_0204166c*);

// JPN: func_0206cb14
extern "C" ARM void func_0206cb14(void* arg0, int arg1, unsigned short arg2) {
    MessageWindow_02021b84* var0 = static_cast<MessageWindow_02021b84*>(arg0);
    if (arg2 >= 0x80) return;
    if (func_02069430(var0, arg2)) return;
    Struct_0204166c* var1 = &var0->unknown_9b8_[arg2];
    if (var1->bitmapIndex_8_ < 0) return;
    if (var0->unknown_17b8_[arg2] == 0) return;
    if (arg1 != var1->unknown_1a_) return;
    int var2 = var0->unknown_17b8_[arg2] - 1;
    var0->unknown_17b8_[arg2] = var2;
    if ((var2 & 0xff) != 0) return;
    func_02041bbc(var1);
    var0->unknown_9b4_ = (var0->unknown_9b4_ - 1) & 0x7f;
}
#else

struct Struct_0204166c;
extern "C" void func_020416c0(struct Struct_0204166c* arg0);

extern "C" ARM bool IsControlCode_02044494(void* window, void* text);

struct Struct_0206b198 {
    char unknown_0_[8];
    int bitmapIndex_8_;
    char unknown_c_[0x1c - 0xc];
};

struct Struct_0204500c_4 {
    char unknown_0_[0x9b4];
    int usedGlyphSlotCount_9b4_;
    Struct_0206b198 glyphSlots_9b8_[0x80];
    unsigned char glyphSlotUseCounts_17b8_[0x80];
};

// USA: ReleaseMessageTextGlyph_0206b198
extern "C" ARM void ReleaseMessageTextGlyph_0206b198(struct Struct_0204500c_4* window, unsigned short code) {
    if (code >= 0x80) return;
    if (IsControlCode_02044494(window, &code)) return;
    struct Struct_0206b198* glyphSlot = &window->glyphSlots_9b8_[code];
    if (glyphSlot->bitmapIndex_8_ < 0) return;
    if (window->glyphSlotUseCounts_17b8_[code] == 0) return;
    int useCount = window->glyphSlotUseCounts_17b8_[code] - 1;
    window->glyphSlotUseCounts_17b8_[code] = useCount;
    if ((useCount & 0xff) != 0) return;
    func_020416c0((struct Struct_0204166c*)glyphSlot);
    window->usedGlyphSlotCount_9b4_ = (window->usedGlyphSlotCount_9b4_ - 1) & 0x7f;
}

#endif
