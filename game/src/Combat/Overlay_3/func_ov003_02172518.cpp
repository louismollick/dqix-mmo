#include <globaldefs.h>


extern "C" void func_ov017_021d0ef8(int arg0, unsigned char* arg1, int arg2, int arg3, int* arg4);

struct Struct_ov003_021714f0 {
    char unknown_0_[0x199];
    unsigned char protagonistObjectIndex_199_;
    char unknown1_19a_[0x1c0 - 0x19a];
    unsigned char unknown_1c0_[0xe0];
    char unknown_2a0_[0x380 - 0x2a0];
    unsigned char unknown_380_[0xe0];
};

// USA: func_ov003_02172518
extern "C" ARM void func_ov003_02172518(struct Struct_ov003_021714f0* arg0, int arg1) {
    unsigned int var0 = 0;
    unsigned char* var1 = arg1 != 0 ? arg0->unknown_1c0_ : arg0->unknown_380_;
    int var2;

    while (var0 < sizeof(arg0->unknown_1c0_)) {
        func_ov017_021d0ef8(arg0->protagonistObjectIndex_199_, var1, sizeof(arg0->unknown_1c0_), var0, &var2);
        var0 += var2;
    }
}
