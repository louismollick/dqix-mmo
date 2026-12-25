#include <globaldefs.h>
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "Graphics/Vector.h"
#include "Input/Input.h"

#if defined(jpn)
#define data_ov015_02194564 data_ov015_02195184
#define func_ov015_0218e670 func_ov015_0218f290
#endif

struct Struct_ov015_0218e670
{
    char unknown_0_[0x24];
    Object3D* unknown_24_;
    char unknown_28_[0x12];
    unsigned char unknown_3a_;
};

struct Struct_ov015_0218e670_2
{
    int unknown_0_;
    Vector3i eye_4_;
    Vector3i target_10_;
};

struct Struct_ov015_02194564_2
{
    Matrix4x3* unknown_0_;
    Matrix4x3* unknown_4_;
    Matrix4x3* unknown_8_;
};

extern Struct_ov015_02194564_2 data_ov015_02194564;
extern "C" Struct_ov015_0218e670_2* func_020100cc(char*);
extern "C" void ResetMatrixStacks_020c5414();
extern "C" void SetCameraOrbitFromEye_0202eab8(Struct_ov015_0218e670_2*);

// USA: func_ov015_0218e670
extern "C" ARM void func_ov015_0218e670(Struct_ov015_0218e670* arg0)
{
    Matrix4x3 var0;
    Matrix4x3 var1;
    Matrix4x3 var2;
    GameState* var3 = GameState::GetInstance();
    if (var3 == NULL)
        return;
    Struct_ov015_0218e670_2* var4 = func_020100cc((char*)var3);
    if (var4 == NULL)
        return;
    bool var5 = false;
    if (arg0->unknown_3a_)
    {
        if (g_keyManager.TestKeysPressed(0x100))
            var5 = true;
    }
    else
        var5 = true;
    if (!var5)
        return;
#if defined(jpn)
    data_ov015_02194564.unknown_0_ = &var0;
    data_ov015_02194564.unknown_8_ = &var1;
    data_ov015_02194564.unknown_4_ = &var2;
#else
    data_ov015_02194564.unknown_8_ = &var0;
    data_ov015_02194564.unknown_0_ = &var1;
    data_ov015_02194564.unknown_4_ = &var2;
#endif
    ResetMatrixStacks_020c5414();
    Nitro3DRenderConfig::SubmitToFifo();
    arg0->unknown_24_->MaybeUpdateBonePositions();
#if defined(jpn)
    data_ov015_02194564.unknown_0_ = NULL;
    data_ov015_02194564.unknown_8_ = NULL;
    data_ov015_02194564.unknown_4_ = NULL;
#else
    data_ov015_02194564.unknown_8_ = NULL;
    data_ov015_02194564.unknown_0_ = NULL;
    data_ov015_02194564.unknown_4_ = NULL;
#endif
    Vector3i var6;
    Vector3i var7;
    Vector3i var8;
    var6.x = var0.translation.x;
    var6.y = var0.translation.y;
    var6.z = var0.translation.z;
    var7.x = var1.translation.x;
    var7.y = var1.translation.y;
    var7.z = var1.translation.z;
    var8.x = var2.translation.x;
    var8.y = var2.translation.y;
    var8.z = var2.translation.z;
    Vector3i var9 = arg0->unknown_24_->GetScale();
    Vector3fixMultiply(&var6, &var9, &var6);
    Vector3fixMultiply(&var7, &var9, &var7);
    Vector3fixMultiply(&var8, &var9, &var8);
    Vector3i var10 = arg0->unknown_24_->position_;
    Vector3fix_Add(&var6, &var10, &var6);
    Vector3fix_Add(&var7, &var10, &var7);
    Vector3fix_Add(&var8, &var10, &var8);
    (var4->target_10_ = var7, var4->eye_4_) = var6;
    SetCameraOrbitFromEye_0202eab8(var4);
}
