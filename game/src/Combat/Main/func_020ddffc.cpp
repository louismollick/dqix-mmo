#include <globaldefs.h>

struct Struct_020ddfb4_2 {
    unsigned char unknown_0_[4];
    unsigned char state_4_;
    unsigned char unknown_5_[0xf];
    int yOffset_14_;
    int scale_18_;
    unsigned char unknown_1c_[4];
    int growthStep_20_;
};

// USA: GrowLoadingSlime_020ddffc
extern "C" ARM void GrowLoadingSlime_020ddffc(struct Struct_020ddfb4_2* slime) {
    slime->scale_18_ = slime->scale_18_ + slime->growthStep_20_;
    if (slime->yOffset_14_ < 0) {
        slime->yOffset_14_ = slime->yOffset_14_ + 1;
    }
    if (slime->scale_18_ >= 0x1000) {
        slime->scale_18_ = 0x1000;
        slime->state_4_ = 3;
    }
}
