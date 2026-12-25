#include <globaldefs.h>

struct Struct_020c2d54 {
    volatile unsigned short divisionControl_0_;
    unsigned char unknown_2_[0xe];
    volatile unsigned int numeratorLow_10_;
    unsigned int unknown_14_;
    volatile long long denominator_18_;
};

// USA: func_020c2d54
extern "C" ARM int FastIntModulus(int arg0, int arg1) {
    struct Struct_020c2d54* var0 = (struct Struct_020c2d54*)0x4000280;
    var0->divisionControl_0_ = 0;
    var0->numeratorLow_10_ = arg0;
    var0->denominator_18_ = (unsigned int)arg1;
    while (var0->divisionControl_0_ & 0x8000) {}
    return *(volatile int*)0x40002a8;
}
