#include <globaldefs.h>
#include "NitroSDK/ColorEffects.h"


extern "C" void DrawFadeQuad_ov023_021dacd4(void*, int, int);

struct Struct_ov023_021dac40 {
#if defined(jpn)
    char unknown_0_[0xd5c];
#else
    char unknown1_0_[0xd98];
#endif
    short fadeTicks_d98_;
    char unknown_d9a_[2];
    int flags_d9c_;
};

enum { Enum_ov023_021dac40_90 = 90, Enum_ov023_021dac40_31 = 31, Enum_ov023_021dac40_16 = 16 };

// USA: UpdateFade_ov023_021dac40
extern "C" ARM void UpdateFade_ov023_021dac40(Struct_ov023_021dac40* menu, int tickCount) {
    if (!(menu->flags_d9c_ & 0x10000)) return;
    menu->fadeTicks_d98_ -= tickCount;
    if (menu->fadeTicks_d98_ < 0) menu->fadeTicks_d98_ = 0;
    if (menu->flags_d9c_ & 0x800000) {
        int transparency = menu->fadeTicks_d98_ * Enum_ov023_021dac40_31 / Enum_ov023_021dac40_90;
        DrawFadeQuad_ov023_021dacd4(menu, 0, Enum_ov023_021dac40_31 - transparency);
        return;
    }
    int adjust = -((Enum_ov023_021dac40_90 - menu->fadeTicks_d98_) * Enum_ov023_021dac40_16) / Enum_ov023_021dac40_90;
    ColorEffect_ConfigureBrightnessAdjust(0x4000050, 0x16, adjust);
}
