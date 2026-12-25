#include <globaldefs.h>

struct Struct_020db3f4_2;
extern "C" ARM void ResetLoadingSlime_020dde64(struct Struct_020db3f4_2* slime);

struct Struct_020dafd4_3 {
    unsigned short appearFrame_0_;
    unsigned short disappearFrame_2_;
    unsigned char unknown_4_[4];
    int x_8_;
    int y_c_;
    unsigned char unknown_10_[0x10];
    int growthStep_20_;
};

// USA: InitLoadingSlime_020dde3c
extern "C" ARM void InitLoadingSlime_020dde3c(struct Struct_020dafd4_3* slime) {
    slime->x_8_ = 0;
    slime->y_c_ = 0;
    slime->appearFrame_0_ = 0;
    slime->disappearFrame_2_ = 0;
    slime->growthStep_20_ = 0x51;
    ResetLoadingSlime_020dde64((struct Struct_020db3f4_2*)slime);
}
