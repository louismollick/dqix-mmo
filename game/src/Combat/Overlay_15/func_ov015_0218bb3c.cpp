#define R(j,u) (u)
#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"

struct Struct_ov015_0218bb3c_2;

struct Struct_ov015_02194564
{
    Matrix4x3* unknown_0_;
    Matrix4x3* unknown_4_;
    Matrix4x3* unknown_8_;
    Matrix4x3 unknown_c_;
    Matrix4x3 unknown_3c_;
    Matrix4x3 unknown_6c_;
};

extern "C" int func_ov015_0218bc9c(Struct_ov015_0218bb3c_2* arg0);

extern unsigned char data_ov015_02193fe0[];
extern Struct_ov015_02194564 data_ov015_02194564;

struct Struct_ov015_0218bb3c
{
    char unknown_0_[8];
    unsigned int unknown_8_;
};

// USA: func_ov015_0218bb3c
extern "C" ARM void func_ov015_0218bb3c(Struct_ov015_0218bb3c* arg0)
{
    if (!(arg0->unknown_8_ & 0x10))
        return;
    if (data_ov015_02193fe0[1] == func_ov015_0218bc9c((Struct_ov015_0218bb3c_2*)arg0) && data_ov015_02194564.unknown_8_ != NULL)
    {
        Nitro3D_GetCurrentPosDirMatrices(data_ov015_02194564.unknown_8_, NULL);
        data_ov015_02194564.unknown_c_ = *data_ov015_02194564.unknown_8_;
        Mat4x3_Multiply(data_ov015_02194564.unknown_8_, Nitro3DRenderConfig::GetInverseViewMatrix(), data_ov015_02194564.unknown_8_);
    }
    if (data_ov015_02193fe0[R(0, 2)] == func_ov015_0218bc9c((Struct_ov015_0218bb3c_2*)arg0) && data_ov015_02194564.unknown_0_ != NULL)
    {
        Nitro3D_GetCurrentPosDirMatrices(data_ov015_02194564.unknown_0_, NULL);
        data_ov015_02194564.unknown_3c_ = *data_ov015_02194564.unknown_0_;
        Mat4x3_Multiply(data_ov015_02194564.unknown_0_, Nitro3DRenderConfig::GetInverseViewMatrix(), data_ov015_02194564.unknown_0_);
    }
    if (data_ov015_02193fe0[R(2, 0)] != func_ov015_0218bc9c((Struct_ov015_0218bb3c_2*)arg0))
        return;
    if (data_ov015_02194564.unknown_4_ == NULL)
        return;
    Nitro3D_GetCurrentPosDirMatrices(data_ov015_02194564.unknown_4_, NULL);
    data_ov015_02194564.unknown_6c_ = *data_ov015_02194564.unknown_4_;
    Mat4x3_Multiply(data_ov015_02194564.unknown_4_, Nitro3DRenderConfig::GetInverseViewMatrix(), data_ov015_02194564.unknown_4_);
}
