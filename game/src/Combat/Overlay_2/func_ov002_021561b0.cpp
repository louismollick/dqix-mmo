#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

struct Struct_ov002_021561b0_2 {
#if defined(jpn)
    char unknown_0_[0x2aa];
#else
    char unknown1_0_[0x47a];
#endif
    unsigned char fontReloadStep_47a_;
    unsigned char unknown_47b_;
    unsigned int flags_47c_;
};

struct Struct_ov002_021561b0 {
    char unknown_0_[0x2000];
    struct Struct_ov002_021561b0_2 unknown_2000_;
};

// USA: UpdateMenuFontReload_ov002_021561b0
extern "C" ARM void UpdateMenuFontReload_ov002_021561b0(struct Struct_ov002_021561b0* menu) {
    unsigned int flags = menu->unknown_2000_.flags_47c_;
    if ((flags & 2) == 0) {
        return;
    }
    unsigned char step = menu->unknown_2000_.fontReloadStep_47a_;
    if (step == 0) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        CancelFontLoad_02094ab0(fontLoader);
        ClearLoadedFontSetForSize_02094b3c(fontLoader, 0xc);
        RequestFontLoad_02094b34(fontLoader, 0x64, 0x208, 0, 0);
        menu->unknown_2000_.fontReloadStep_47a_ = menu->unknown_2000_.fontReloadStep_47a_ + 1;
        return;
    }
    if (step != 1) {
        return;
    }
    if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) {
        return;
    }
    menu->unknown_2000_.flags_47c_ = menu->unknown_2000_.flags_47c_ & ~2;
    menu->unknown_2000_.fontReloadStep_47a_ = 0;
}
