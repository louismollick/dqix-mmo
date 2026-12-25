#include "host.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"

struct SpriteTextManager_0203c35c {
    unsigned char unknown1_0_[0x504];
    int isSubScreen_504_;
    int unknown_508_;
    unsigned int paletteOffset_50c_;
};
struct MessageWindow_0203c35c_2 {
    unsigned char unknown_0_[0x60];
    unsigned short* unknown_60_;
};
struct ColorScale_020e78c4 {
    float red_0_;
    float green_4_;
    float blue_8_;
};
extern "C" int GetMessageWindow_020421a0();
extern const ColorScale_020e78c4 gSpriteTextPaletteColorScales_020e78c4[7];
extern const float data_020e78b0[5];
extern const unsigned short gSpriteTextPaletteLastColors_020e78a0[7];

// USA: LoadSpriteTextPalettes_0203c35c
extern "C" ARM void LoadSpriteTextPalettes_0203c35c(SpriteTextManager_0203c35c* spriteTextManager) {
    unsigned short palette[16] __attribute__((aligned(4))) = {};
    unsigned short* palettes = ((MessageWindow_0203c35c_2*)GetMessageWindow_020421a0())->unknown_60_;
    unsigned int palettesSize = 0xe0;
    memset(palettes, 0, palettesSize);
    for (unsigned int i = 0; i < 7; i++) {
        palette[1] = 0x294a;
        if (i == 6) palette[1] = 0x18c6;
        for (int j = 0; j < 5; j++) {
            int red = (int)(data_020e78b0[j] * gSpriteTextPaletteColorScales_020e78c4[i].red_0_);
            int green = (int)(data_020e78b0[j] * gSpriteTextPaletteColorScales_020e78c4[i].green_4_);
            int blue = (int)(data_020e78b0[j] * gSpriteTextPaletteColorScales_020e78c4[i].blue_8_);
            red >>= 3;
            green >>= 3;
            blue >>= 3;
            palette[j + 2] = red | (green << 5) | (blue << 10);
        }
        palette[15] = gSpriteTextPaletteLastColors_020e78a0[i];
        memcpy(palettes + i * 16, palette, sizeof(palette));
    }
    host_sprite_text_palette(palettes);
    CleanInvalidateCacheRange((const void*)(palettes), palettesSize);
    if (spriteTextManager->isSubScreen_504_ == 0) LoadToMainObjStandardPalette(palettes, spriteTextManager->paletteOffset_50c_, palettesSize);
    else if (spriteTextManager->isSubScreen_504_ == 1) LoadToSubObjStandardPalette(palettes, spriteTextManager->paletteOffset_50c_, palettesSize);
}
