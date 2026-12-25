#include <globaldefs.h>

struct Struct_ov003_0215917c { unsigned char unknown_0_[0x589]; unsigned char optionCount_589_; unsigned char options_58a_[6]; };

// USA: SetChurchServiceMenuOptions_ov003_0215917c
extern "C" ARM void SetChurchServiceMenuOptions_ov003_0215917c(struct Struct_ov003_0215917c* church, int optionMask) {
    church->optionCount_589_ = 0;
    if (optionMask & 1) church->options_58a_[church->optionCount_589_++] = 0;
    if (optionMask & 2) church->options_58a_[church->optionCount_589_++] = 1;
    if (optionMask & 4) church->options_58a_[church->optionCount_589_++] = 2;
    if (optionMask & 8) church->options_58a_[church->optionCount_589_++] = 3;
    if (optionMask & 0x10) church->options_58a_[church->optionCount_589_++] = 4;
    if (optionMask & 0x20) church->options_58a_[church->optionCount_589_++] = 5;
}
