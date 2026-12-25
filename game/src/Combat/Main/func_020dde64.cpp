#include <globaldefs.h>

struct Struct_020db3f4_2 {
    unsigned char unknown_0_[4];
    unsigned char state_4_;
    unsigned char unknown_5_[0xb];
    int xOffset_10_;
    int yOffset_14_;
    int scale_18_;
    int wobbleAngle_1c_;
    unsigned char unknown_20_[4];
    unsigned char colorFlags_24_;
};

// USA: ResetLoadingSlime_020dde64
extern "C" ARM void ResetLoadingSlime_020dde64(struct Struct_020db3f4_2* slime) {
    slime->state_4_ = 0;
    slime->scale_18_ = 0;
    slime->wobbleAngle_1c_ = 0;
    slime->xOffset_10_ = 0;
    slime->yOffset_14_ = 0;
    slime->colorFlags_24_ = 0;
}
