#include <globaldefs.h>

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

