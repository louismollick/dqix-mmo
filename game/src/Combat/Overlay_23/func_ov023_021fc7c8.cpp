#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

struct Struct_ov023_021fc7c8
{
    char unknown_0_[0xc12];
    unsigned char isLoading_c12_;
    char unknown_c13_[0xc20 - 0xc13];
};

class Struct_ov023_021fc7c8_2
{
public:
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    unsigned char unknown_c_;
    char unknown_d_[3];
    const char* unknown_10_;
    void* unknown_14_;
    void* unknown_18_;
    int unknown_1c_;
    Struct_ov023_021fc7c8 characterModels_20_[2];
    int unknown_1860_;
    unsigned char shownModelIndex_1864_0_ : 1;
    unsigned char isReturningToFront_1864_1_ : 1;
    unsigned char unknown_1864_2_ : 1;
    unsigned char isModelSwapPending_1864_3_ : 1;
    void (**pRotateLeftCallback_1868_)(void* script);
    void (**pRotateRightCallback_186c_)(void* script);

    virtual void inline_ov023_021fc7c8(void* arg0);
};

struct Struct_ov009_02188454;

extern "C" void func_020c54a4(int, unsigned int, unsigned int, unsigned short);
extern "C" void UpdateCharacterModelLoad_ov023_021e5020(Struct_ov023_021fc7c8* characterModel);
extern "C" Vector3i GetCharacterModelRotation_ov023_021e613c(Struct_ov023_021fc7c8* rotation);
extern "C" char* GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void EaseCameraEyeTo_0202ee38(char*, int, int);
extern "C" void EaseCameraTargetTo_0202ee58(char*, int, int);
extern "C" void SetCharacterModelRotation_ov023_021e6088(void* characterModel, Struct_ov009_02188454* rotation);

extern const Vector3i data_ov023_021fda08;
extern const Vector3i data_ov023_021fd9fc;
extern const Vector3i data_ov023_021fd9f0;
extern const Vector3i data_ov023_021fd9e4;

// USA: UpdateMenuCharacterModel_ov023_021fc7c8
extern "C" ARM void UpdateMenuCharacterModel_ov023_021fc7c8(Struct_ov023_021fc7c8_2* modelObject, void* menu)
{
    func_020c54a4(0, 0, 0, 0);
    GameState* gameState = GameState::GetInstance();
    unsigned int tickCount = gameState->GetTickCount();
    if (tickCount == 0)
        tickCount = 1;
    UpdateCharacterModelLoad_ov023_021e5020(&modelObject->characterModels_20_[0]);
    UpdateCharacterModelLoad_ov023_021e5020(&modelObject->characterModels_20_[1]);
    if (modelObject->isModelSwapPending_1864_3_)
    {
        int nextModelIndex = (modelObject->shownModelIndex_1864_0_ + 1) % 2;
        if (!modelObject->characterModels_20_[nextModelIndex].isLoading_c12_)
        {
            modelObject->shownModelIndex_1864_0_ = nextModelIndex;
            modelObject->isModelSwapPending_1864_3_ = 0;
        }
    }
    Struct_ov023_021fc7c8* model = &modelObject->characterModels_20_[modelObject->shownModelIndex_1864_0_];
    Vector3i rotation = GetCharacterModelRotation_ov023_021e613c(model);
    int angleToFront = fix32ReduceAngle0To2Pi(0x1eb - rotation.y);
    int newAngle = 0;
    if (g_keyManager.TestKeysHeld(0x200) && g_keyManager.TestKeysHeld(0x100))
    {
        if (!modelObject->isReturningToFront_1864_1_)
            modelObject->isReturningToFront_1864_1_ = 1;
    }
    if (g_keyManager.TestKeysHeld(0x40))
    {
        const Vector3i closeUpEye = data_ov023_021fda08;
        const Vector3i closeUpTarget = data_ov023_021fd9fc;
        char* camera = GetFollowCamera_020100f8((char*)gameState);
        SetCameraFlags_020a28a0((unsigned char*)camera, 2);
        EaseCameraEyeTo_0202ee38(camera, (int)&closeUpEye, 0xa000);
        EaseCameraTargetTo_0202ee58(camera, (int)&closeUpTarget, 0xa000);
    }
    else if (g_keyManager.TestKeysHeld(0x80))
    {
        const Vector3i defaultEye = data_ov023_021fd9f0;
        const Vector3i defaultTarget = data_ov023_021fd9e4;
        char* camera = GetFollowCamera_020100f8((char*)gameState);
        ClearCameraFlags_020a28b0((unsigned char*)camera, 2);
        EaseCameraEyeTo_0202ee38(camera, (int)&defaultEye, 0xa000);
        EaseCameraTargetTo_0202ee58(camera, (int)&defaultTarget, 0xa000);
    }
    if (modelObject->isReturningToFront_1864_1_)
    {
        if (angleToFront >= 0 && angleToFront < 0x3244)
        {
            newAngle = rotation.y + angleToFront / 12;
            for (unsigned int i = 0; i < tickCount - 1; i++)
                newAngle += fix32ReduceAngle0To2Pi(0x1eb - newAngle) / 12;
        }
        else if (angleToFront >= 0x3244 && angleToFront < 0x6488)
        {
            newAngle = rotation.y - (0x6488 - angleToFront) / 12;
            for (unsigned int i = 0; i < tickCount - 1; i++)
                newAngle -= (0x6488 - fix32ReduceAngle0To2Pi(0x1eb - newAngle)) / 12;
        }
        rotation.y = fix32ReduceAngle0To2Pi(newAngle);
        int remainingAngle = fix32ReduceAngle0To2Pi(0x1eb - newAngle);
        int angleDistance = remainingAngle < 0 ? -remainingAngle : remainingAngle;
        if (angleDistance < 0x28)
        {
            modelObject->isReturningToFront_1864_1_ = 0;
        }
        else
        {
            angleDistance = 0x6488 - remainingAngle;
            if (angleDistance < 0)
                angleDistance = -angleDistance;
            if (angleDistance < 0x28)
                modelObject->isReturningToFront_1864_1_ = 0;
        }
        if (!modelObject->isReturningToFront_1864_1_)
            rotation.y = 0x1eb;
    }
    else if (g_keyManager.TestKeysHeld(0x200))
    {
        if (modelObject->pRotateLeftCallback_1868_ != NULL)
        {
            (*modelObject->pRotateLeftCallback_1868_)(menu);
            rotation = GetCharacterModelRotation_ov023_021e613c(model);
        }
        else
        {
            rotation.y += (int)(4096.0f * (0.08f * tickCount));
            rotation.y = fix32ReduceAngle0To2Pi(rotation.y);
        }
    }
    else if (g_keyManager.TestKeysHeld(0x100))
    {
        if (modelObject->pRotateRightCallback_186c_ != NULL)
        {
            (*modelObject->pRotateRightCallback_186c_)(menu);
            rotation = GetCharacterModelRotation_ov023_021e613c(model);
        }
        else
        {
            rotation.y += (int)(4096.0f * (-0.08f * tickCount));
            rotation.y = fix32ReduceAngle0To2Pi(rotation.y);
        }
    }
    SetCharacterModelRotation_ov023_021e6088(model, (Struct_ov009_02188454*)&rotation);
}
