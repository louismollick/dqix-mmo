#include <globaldefs.h>

extern "C" void RunDivider();

struct Struct_020c2d18 {
    volatile unsigned short divisionControl_0_;
    unsigned char unknown_2_[0xe];
    volatile int numeratorLow_10_;
    volatile int unknown_14_;
    volatile long long denominator_18_;
};

// USA: func_020c2d18
extern "C" ARM int FastIntDivide(int arg0, unsigned int arg1) {
    struct Struct_020c2d18* var0 = (struct Struct_020c2d18*)0x4000280;
    var0->divisionControl_0_ = 0;
    var0->numeratorLow_10_ = arg0;
    var0->denominator_18_ = arg1;
    RunDivider();
    return *(volatile int*)0x40002a0;
}
