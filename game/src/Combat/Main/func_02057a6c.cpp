#include <globaldefs.h>

extern "C" void DrawEffectSlot_02059f54(void* effectSlot, int objectIndex);

struct Struct_02057a6c_2 {
    char unknown_0_[0xb2];
    short unknown_b2_;                 // 0xb2
    char unknown_b4_[0x18];            // 0xb4..0xcb
    unsigned char unknown_cc_0_ : 1;       // 0xcc bit0
    unsigned char isFixedView_cc_1_ : 1;       // bit1 (0x2)
    unsigned char unknown_cc_2_ : 1;
    unsigned char unknown_cc_3_ : 1;
    unsigned char unknown_cc_4_ : 1;
    unsigned char unknown_cc_5_ : 1;
    unsigned char unknown_cc_6_ : 1;
    unsigned char unknown_cc_7_ : 1;
    char unknown_cd_[7];               // 0xcd..0xd3
};

struct Struct_02057a6c {
    char unknown_0_[8];
    struct Struct_02057a6c_2 unknown_8_[16];
};

// USA: DrawFixedViewEffects_02057a6c
extern "C" ARM void DrawFixedViewEffects_02057a6c(struct Struct_02057a6c* effectManager) {
    int i;
    for (i = 0; i < 16; i++) {
        if (effectManager->unknown_8_[i].isFixedView_cc_1_) {
            DrawEffectSlot_02059f54(&effectManager->unknown_8_[i], i + 0xd0);
        }
    }
}
