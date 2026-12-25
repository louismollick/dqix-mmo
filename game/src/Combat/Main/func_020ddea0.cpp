#include <globaldefs.h>

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

struct Struct_020de0ec;
extern "C" void PickLoadingSlimeColor_020de0ec(struct Struct_020de0ec* slime);

struct Struct_020ddea0_2;
extern "C" void AnimateLoadingSlime_020ddfb4(struct Struct_020ddea0_2* slime);

extern "C" int fix32_Divide(unsigned int arg0, unsigned int arg1);

extern "C" void* func_0203bd08(void);
extern "C" void* func_0203be4c(void* arg0);
extern "C" void* func_0203be40(void* arg0);

struct Struct_020ddea0 {
    unsigned short appearFrame_0_;
    unsigned short disappearFrame_2_;
    unsigned char state_4_;
    unsigned char unknown_5_[3];
    int x_8_;
    int y_c_;
    int xOffset_10_;
    int yOffset_14_;
    int scale_18_;
};

struct Struct_020ddea0_3 {
    unsigned int words01_0_;
    unsigned short word2_4_;
    short rotScaleData_6_;
};

// USA: UpdateLoadingSlime_020ddea0
extern "C" ARM void UpdateLoadingSlime_020ddea0(Struct_020ddea0* slime, unsigned short frame, unsigned int oamIndex, unsigned int characterIndex, unsigned char isSubScreen, unsigned char paletteIndex) {
    if (slime->state_4_ == 0) {
        if (slime->disappearFrame_2_ <= frame) return;
        if (frame < slime->appearFrame_0_) return;
        slime->state_4_ = 2;
        PickLoadingSlimeColor_020de0ec((struct Struct_020de0ec*)slime);
        return;
    }

    if (frame >= slime->disappearFrame_2_) {
        slime->state_4_ = 4;
    }
    AnimateLoadingSlime_020ddfb4((struct Struct_020ddea0_2*)slime);

    void* oamManager = func_0203bd08();
    Struct_020ddea0_3* oamEntries = (Struct_020ddea0_3*)func_0203be4c(oamManager);
    if (isSubScreen == 0) {
        oamEntries = (Struct_020ddea0_3*)func_0203be40(oamManager);
    }

    unsigned int spriteX = slime->x_8_ + slime->xOffset_10_;
    int spriteY = slime->y_c_ + slime->yOffset_14_;
    int scale = slime->scale_18_;
    if (slime->scale_18_ <= 1) {
        scale = 0xa;
        spriteY = 0xc0;
        spriteX = 0x100;
    }

    int inverseScale = fix32_Divide(0x1000, scale);

    oamEntries[oamIndex].words01_0_ = (spriteY & 0xff) | ((oamIndex >> 2) << 0x19) | 0x40000000 | ((spriteX << 0x17) >> 7) | 0x300;
    oamEntries[oamIndex].word2_4_ = characterIndex | (paletteIndex << 0xc);
    Struct_020ddea0_3* spriteEntry = (Struct_020ddea0_3*)((char*)oamEntries + oamIndex * 8);
    spriteEntry->word2_4_ &= ~0xc00;
    spriteEntry->rotScaleData_6_ = (short)(inverseScale >> 4);
    *(unsigned short*)((char*)spriteEntry + 0xe) = 0;
    *(unsigned short*)((char*)spriteEntry + 0x16) = 0;
    *(short*)((char*)spriteEntry + 0x1e) = (short)(inverseScale >> 4);
}
