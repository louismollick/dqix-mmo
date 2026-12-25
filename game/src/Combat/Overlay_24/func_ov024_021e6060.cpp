#include <globaldefs.h>

struct Struct_ov024_021e6060_2 {
    char unknown_0_[0x2c];
    unsigned int unknown_2c_0_ : 10;
    unsigned int unknown_2d_2_ : 4;
    unsigned int unknown_2d_6_ : 18;
};

struct Struct_ov024_021e6060 {
    virtual void inline_ov024_021e6060();
};

typedef void (Struct_ov024_021e6060::*Type_ov024_021e6060)(int id, Struct_ov024_021e6060_2* rec, int amount);

extern unsigned int data_ov024_02200144[];
extern Type_ov024_021e6060 gNullMemberFunctionPointer_020e6d5c;
extern Type_ov024_021e6060 gActionAfterEffectMethods_ov024_021ff3f8[0xb];

// USA: func_ov024_021e6060
extern "C" ARM void func_ov024_021e6060(Struct_ov024_021e6060* arg0, int arg1, Struct_ov024_021e6060_2* arg2, int arg3) {
    if (!(data_ov024_02200144[1] & 1)) {
        gActionAfterEffectMethods_ov024_021ff3f8[0] = gNullMemberFunctionPointer_020e6d5c;
        gActionAfterEffectMethods_ov024_021ff3f8[7] = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_02200144[1] |= 1;
    }
    if (arg2->unknown_2d_2_ >= 0xb) return;
    if (gActionAfterEffectMethods_ov024_021ff3f8[arg2->unknown_2d_2_] == 0) return;
    (arg0->*gActionAfterEffectMethods_ov024_021ff3f8[arg2->unknown_2d_2_])(arg1, arg2, arg3);
}
