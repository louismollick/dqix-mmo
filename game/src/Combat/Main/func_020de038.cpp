#include <globaldefs.h>

extern "C" long long ComputeFixedPointSine_020c3260(int);
extern "C" float ConvertInt64ToFloat_0200c700(long long);
extern "C" int fix32_Divide(unsigned int, unsigned int);

struct Struct_020de038 {
    char unknown_0_[4];
    unsigned char state_4_;
    char unknown_5_[0xb];
    int xOffset_10_;
    char unknown_14_[8];
    int wobbleAngle_1c_;
};

// USA: WobbleLoadingSlime_020de038
extern "C" ARM void WobbleLoadingSlime_020de038(struct Struct_020de038* slime) {
    float sine;
    int fixedSine;
    int wobble;

    slime->wobbleAngle_1c_ = slime->wobbleAngle_1c_ + 0x800;
    sine = ConvertInt64ToFloat_0200c700(ComputeFixedPointSine_020c3260(slime->wobbleAngle_1c_)) / 4294967296.0f;
    fixedSine = (int)(sine * 4096.0f);
    wobble = fix32_Divide(
        (unsigned int)(((long long)(0xc800 - slime->wobbleAngle_1c_) * fixedSine + 0x800) >> 12), 0x3000);
    slime->xOffset_10_ = (int)((float)wobble / 4096.0f);
    if (slime->wobbleAngle_1c_ >= 0xc800) {
        slime->wobbleAngle_1c_ = 0;
        slime->state_4_ = 1;
    }
}
