#include <globaldefs.h>

struct Struct_020437bc {
    short unknown_0_, unknown_2_, unknown_4_, unknown_6_;
};

extern const unsigned char data_020e7ade[][8];

// USA: func_020437bc
extern "C" ARM void func_020437bc(unsigned short* arg0, const Struct_020437bc* arg1, int arg2) {
    if (arg0 == NULL || arg1 == NULL) return;
    if (arg1->unknown_4_ == 0 || arg1->unknown_6_ == 0) return;
    short var9;
    const unsigned char* var10 = data_020e7ade[arg2];
    short var11 = arg1->unknown_0_;
    short var12 = arg1->unknown_2_;
    short var13 = var11 + arg1->unknown_4_;
    var9 = var12 + arg1->unknown_6_;
    var11 >>= 3;
    var12 >>= 3;
    var13 >>= 3;
    var9 >>= 3;
    short var14 = var12 * 32;
    short var15 = var9 * 32;
    (arg0 + var14)[var11] = var10[0] - 0x13;
    (arg0 + var14)[var13] = var10[1] - 0x13;
    (arg0 + var15)[var11] = var10[2] - 0x13;
    (arg0 + var15)[var13] = var10[3] - 0x13;
    for (short var16 = var11 + 1; var16 < var13; var16++) {
        (arg0 + var14)[var16] = var10[4] - 0x13;
        (arg0 + var15)[var16] = var10[5] - 0x13;
    }
    for (short var17 = var12 + 1; var17 < var9; var17++) {
        short var18 = var17 * 32;
        (arg0 + var18)[var11] = var10[6] - 0x13;
        (arg0 + var18)[var13] = var10[7] - 0x13;
    }
    for (short var19 = var12 + 1; var19 < var9; var19++) {
        short var20 = var19 * 32;
        for (short var21 = var11 + 1; var21 < var13; var21++) {
            (arg0 + var20)[var21] = 1;
        }
    }
}
