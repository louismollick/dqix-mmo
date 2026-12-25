#include <globaldefs.h>

struct Struct_020c2cf0 {
    volatile unsigned short divisionControl_0_;
    unsigned char unknown_2_[0xe];
    volatile unsigned int numeratorLow_10_;
    volatile unsigned int numeratorHigh_14_;
    volatile unsigned int denominatorLow_18_;
    volatile unsigned int denominatorHigh_1c_;
};

// USA: func_020c2cf0
extern "C" ARM void fix32_QueueComputeQuotient(unsigned int arg0, unsigned int arg1) {
    struct Struct_020c2cf0* var0 = (struct Struct_020c2cf0*)0x4000280;
    var0->divisionControl_0_ = 1;
    var0->numeratorLow_10_ = 0;
    var0->numeratorHigh_14_ = arg0;
    var0->denominatorLow_18_ = arg1;
    var0->denominatorHigh_1c_ = 0;
}
