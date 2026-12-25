#include <globaldefs.h>
#include <NitroSDK/Cache.h>
#include "Graphics/BGLayer.h"


struct Struct_0204cb20 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_0_ : 4;
    unsigned char unknown_1c_4_ : 4;
    inline int inline_0204cb20() { return unknown_1c_4_; }
};
struct Struct_0204cb20_2 {
    int unknown_0_;
    Struct_0204cb20* pBGLayer_4_;
    void* pCharacterData_8_;
    char unknown_c_[0xa0 - 0xc];
    int characterDataOffset_a0_;
    int characterDataSize_a4_;
    short unknown_a8_, height_aa_;
    short unknown_ac_, unknown_ae_;
    short unknown_b0_, unknown_b2_, unknown_b4_, lineHeight_b6_;
    char unknown_b8_[0xc7 - 0xb8];
    unsigned char fontSize_c7_;
};
extern "C" void __clear(void*, unsigned int);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void func_02046608(void*, int, const char*, char*, int, int, unsigned char);
extern "C" int func_0204e3e0(Struct_0204cb20_2*, char*, int, unsigned char, unsigned char, unsigned char);
extern "C" void func_0204cd60(Struct_0204cb20_2*, char*, int, int);
extern "C" void func_02050100(Struct_0204cb20_2*, int);
typedef void (*Type_0204cb20)(void*, int, unsigned int);

// USA: func_0204cb20
extern "C" ARM void func_0204cb20(Struct_0204cb20_2* arg0, const char* arg1, bool arg2, unsigned char arg3) {
    char var12[0x800];
    short var13;
    short var14;
    short var15;
    short var16;
    short var17;
    int var18;
    int var19;
    short var20;
    if (arg0->pBGLayer_4_ && arg0->pCharacterData_8_ && arg1) {
        var20 = arg0->unknown_a8_;
        var13 = arg0->height_aa_;
        var18 = (var20 << 3) - 4;
        var17 = arg0->unknown_b0_;
        var14 = arg0->unknown_b2_;
        if (arg2) var18 = 0x100;
        var15 = arg0->unknown_b4_;
        var16 = arg0->lineHeight_b6_;
        var19 = arg0->characterDataSize_a4_;
        __clear(var12, sizeof(var12));
        func_02046608(GetMessageWindow_020421a0(), arg0->fontSize_c7_, arg1, var12, var18, var17, arg3);
        int var21 = func_0204e3e0(arg0, var12, 0, 0, arg2, arg3);
        arg0->unknown_a8_ = var20;
        arg0->height_aa_ = var13;
        arg0->unknown_b0_ = var17;
        arg0->unknown_b2_ = var14;
        arg0->unknown_b4_ = var15;
        arg0->lineHeight_b6_ = var16;
        arg0->characterDataSize_a4_ = var19;
        func_0204cd60(arg0, var12, var21, arg3);
        func_02050100(arg0, 0);
        int var22 = arg0->pBGLayer_4_->inline_0204cb20();
        int var23 = arg0->pBGLayer_4_->unknown_1c_0_;
        Type_0204cb20 var24 = ((Type_0204cb20)GetCharVRAMLoadProc(var23, var22));
        CleanInvalidateCacheRange((const void*)(arg0->pCharacterData_8_), arg0->characterDataSize_a4_);
        var24(arg0->pCharacterData_8_, arg0->characterDataOffset_a0_, arg0->characterDataSize_a4_);
    }
}
