#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct Struct_ov006_021580b8
{
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[0x28 - 0x1c];
};

struct Struct_ov008_02188d74;


extern const signed char data_ov008_0218b300[2];
extern const unsigned char data_ov008_0218b30c[4][2];
extern const int data_ov008_0218b314[2];

struct Struct_ov008_021842a0_2
{
    char unknown_0_[0x730];
    Struct_ov008_02188d74* unknown_730_;
    Struct_ov006_021580b8* unknown_734_;
    char unknown_738_[0x74c - 0x738];
    unsigned char entryCount_74c_;
    char unknown_74d_[0xb18 - 0x74d];
    int flags_b18_;
    char unknown_b1c_[0xb29 - 0xb1c];
    unsigned char firstVisibleIndex_b29_;
};

// USA: func_ov008_02188934
extern "C" ARM void func_ov008_02188934(Struct_ov008_021842a0_2* arg0)
{
    if (arg0->unknown_730_ == NULL)
        return;
    int var0 = arg0->flags_b18_;
    if (!(var0 & 0x10))
        return;
    if (!(var0 & 0x80000))
        return;
    for (int var1 = 0; var1 < 2; var1++)
    {
        unsigned char var2 = arg0->firstVisibleIndex_b29_;
        if (arg0->entryCount_74c_ == 7 && var2 == 1)
            var2 = 2;
        if (data_ov008_0218b30c[var2][var1])
        {
            Struct_ov006_021580b8* var3 = &arg0->unknown_734_[data_ov008_0218b300[var1]];
            var3->positionX_14_ = 0x46000;
            var3->positionY_18_ = data_ov008_0218b314[var1];
            ((OBJSpriteSet*)((int)arg0->unknown_730_))->SetMetatilePriority((OBJSpriteSet::Metatile*)(&arg0->unknown_734_[data_ov008_0218b300[var1]]), 1);
            ((OBJSpriteSet*)(arg0->unknown_730_))->DrawMetatile((OBJSpriteSet::Metatile*)(&arg0->unknown_734_[data_ov008_0218b300[var1]]));
        }
    }
}
