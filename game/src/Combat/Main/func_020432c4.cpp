#include <globaldefs.h>
#include "Graphics/VRAMStaging.h"

struct Struct_0204166c;
extern "C" void func_020416c0(struct Struct_0204166c* arg0);

extern "C" void UpdateMessageWindowGraphics_020439b0(void* window, int arg1);

extern int gMessageGlyphPaletteAddress_021077fc;
extern int gMessageGlyphPalette_020e7af8;

struct TextureVRAMArea_020432c4 {
    char unknown_0_[0x68];
    unsigned int paletteAllocation_68_0_ : 16;
};

// USA: InitMessageGlyphs_020432c4
extern "C" ARM void InitMessageGlyphs_020432c4(char* window) {
    struct TextureVRAMArea_020432c4* textureVRAMArea = *(struct TextureVRAMArea_020432c4**)(window + (
0x1e28
));
    int slot;

    if (textureVRAMArea != 0) {
        gMessageGlyphPaletteAddress_021077fc = textureVRAMArea->paletteAllocation_68_0_ << 3;
    }

    StageMemoryToVRAM(VRAMSubregion_TexturePalette, &gMessageGlyphPalette_020e7af8, gMessageGlyphPaletteAddress_021077fc, 0x20, true, true);

    for (slot = 0; slot < 0x80; slot++) {
        func_020416c0((struct Struct_0204166c*)(window + 0x9b8 + slot * 0x1c));
        *(unsigned char*)(window + slot + 0x17b8) = 0;
    }

    UpdateMessageWindowGraphics_020439b0(window, 0);
}
