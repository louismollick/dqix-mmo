#include <globaldefs.h>
#include "Graphics/TextureArena.h"

struct Struct_0204166c;
extern "C" void func_020416c0(struct Struct_0204166c* arg0);

struct TextureVRAMArea_0203d028;

struct MessageWindow_02045cac {
    char unknown1_0_[0x9b4];
    int usedGlyphSlotCount_9b4_;
    unsigned char glyphSlots_9b8_[0xe00];
    unsigned char glyphSlotUseCounts_17b8_[0x80];
    char unknown_1838_[0x19b0 - 0x1838];
    unsigned char unknown_19b0_;
    char unknown_19b1_[0x1e28 - 0x19b1];
    void* pTextureArena_1e28_;
};

// USA: ClearMessageGlyphs_02045cac
extern "C" ARM void ClearMessageGlyphs_02045cac(struct MessageWindow_02045cac* window) {
    window->unknown_19b0_ = 1;
    window->usedGlyphSlotCount_9b4_ = 0;
    for (int slot = 0; slot < 0x80; slot++) {
        func_020416c0((struct Struct_0204166c*)(window->glyphSlots_9b8_ + slot * 0x1c));
        window->glyphSlotUseCounts_17b8_[slot] = 0;
    }
    if (window->pTextureArena_1e28_ != NULL) {
        ((TextureArena*)((struct TextureVRAMArea_0203d028*)window->pTextureArena_1e28_))->Reset();
    }
}
