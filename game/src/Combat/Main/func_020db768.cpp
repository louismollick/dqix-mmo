#include <globaldefs.h>

struct Struct_020db3a8;
extern "C" int func_020db3a8(Struct_020db3a8* arg0);
extern "C" int IsLoadingSlimeOrange_020de13c(unsigned char* slime);
extern "C" int IsLoadingSlimeGray_020de148(unsigned char* slime);
extern "C" void UpdateLoadingSlime_020ddea0(void* slime, unsigned short frame, unsigned char oamIndex, void* characterIndex, unsigned char isSubScreen, int paletteIndex);

struct Struct_020db5ec {
    unsigned char unknown_0_[0x3c];
    unsigned char isSubScreen_3c_;
    unsigned char unknown_3d_[0x6e - 0x3c - 1];
    unsigned short animationFrame_6e_;
    unsigned char slimes_70_[3][0x28];
};

// USA: UpdateLoadingSlimes_020db768
extern "C" ARM void UpdateLoadingSlimes_020db768(Struct_020db5ec* indicator, void* slimeCharacterIndex) {
    indicator->animationFrame_6e_ = (indicator->animationFrame_6e_ + 1) % 0xbe;
    for (int i = 0; i < 3; i++) {
        unsigned char* slime = indicator->slimes_70_[i];
        void* characterIndex = slimeCharacterIndex;
        if (IsLoadingSlimeOrange_020de13c(slime)) {
            characterIndex = (char*)slimeCharacterIndex + 4;
        } else if (IsLoadingSlimeGray_020de148(slime)) {
            characterIndex = (char*)slimeCharacterIndex + 8;
        }
        int paletteIndex = 0xf;
        if (func_020db3a8((Struct_020db3a8*)indicator)) paletteIndex = 0xe;
        UpdateLoadingSlime_020ddea0(slime, indicator->animationFrame_6e_, (unsigned char)(i * 4 + 4), characterIndex, indicator->isSubScreen_3c_, paletteIndex);
    }
}
