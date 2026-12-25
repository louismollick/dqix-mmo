#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" unsigned char gDefaultAppearanceEquipmentItemIds_020e8bd8[];

struct Appearance_020827c4 {
    unsigned char unknown_0_[0x14];
    unsigned char unknown_14_;
    unsigned char unknown_15_;
    unsigned short unknown_16_;
    unsigned short widthScale_18_;
    unsigned short heightScale_1a_;
};

// USA: InitAppearance_020827c4
extern "C" ARM void InitAppearance_020827c4(struct Appearance_020827c4* appearance) {
    memcpy(appearance, gDefaultAppearanceEquipmentItemIds_020e8bd8, 0x14);
    appearance->unknown_14_ = appearance->unknown_14_ & ~1;
    appearance->unknown_14_ = (appearance->unknown_14_ & ~0xE) | 4;
    appearance->unknown_14_ = appearance->unknown_14_ & ~0xF0;
    appearance->unknown_15_ = appearance->unknown_15_ & ~0xF;
    appearance->widthScale_18_ = 0x1000;
    appearance->heightScale_1a_ = 0x1000;
    appearance->unknown_16_ = 0x36B7;
}
