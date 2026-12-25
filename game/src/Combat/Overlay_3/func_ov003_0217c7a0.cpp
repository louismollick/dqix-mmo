#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Matrix.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct BGLayer_0204b010;
struct BGLayer_02020cb8_3;

struct Struct_ov003_0217c7a0
{
    char unknown_0_[0x10];
    Vector3i target_10_;
};

struct Struct_02000c9c_89
{
    char unknown_0_[0x20];
};

struct Struct_ov003_0217c7a0_2
{
    SafeAllocator* pParentAllocator_0_;
    SafeAllocator modelAllocator_4_;
    SafeAllocator subBGAllocator_18_;
    SafeAllocator mainBGAllocator_2c_;
    Struct_02000c9c_89 subBGLayer_40_;
    Struct_02000c9c_89 mainBGLayer_60_;
    char unknown_80_[0x130 - 0x80];
    int modelLoadTaskId_130_;
    int enemyAppearanceBGLoadTaskId_134_;
    int scriptBGLoadTaskId_138_;
    char unknown_13c_[0x141 - 0x13c];
    signed char step_141_;
    char unknown_142_;
    unsigned char isFinished_143_;
    Vector3i savedCameraTarget_144_;
    int savedCameraOrbit_150_[3];
};

extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);
extern "C" void EnableCameraFollow_020a2794(void* camera);
extern "C" void RestoreSavedFollowCameraAngle_020a2744(char* camera);
extern "C" int func_ov003_0217c2a0(int arg0);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);

// USA: EndEnemyAppearance_ov003_0217c7a0
extern "C" ARM void EndEnemyAppearance_ov003_0217c7a0(Struct_ov003_0217c7a0_2* legacyBossMapGift)
{
    GameResources* gameResources = GetGameResources();
    if (legacyBossMapGift->step_141_ == 0)
    {
        SetBrightness(gameResources, -16, 0x3c);
        legacyBossMapGift->step_141_++;
    }
    else if (legacyBossMapGift->step_141_ == 1)
    {
        if (IsBrightnessTransitionActive(gameResources))
            return;

        GameState* gameState = GameState::GetInstance();
        void* block;

        block = legacyBossMapGift->modelAllocator_4_.GetSignedAllocator();
        if (block)
        {
            legacyBossMapGift->modelAllocator_4_.Destroy();
            legacyBossMapGift->pParentAllocator_0_->Free(block);
        }
        block = legacyBossMapGift->subBGAllocator_18_.GetSignedAllocator();
        if (block)
        {
            legacyBossMapGift->subBGAllocator_18_.Destroy();
            legacyBossMapGift->pParentAllocator_0_->Free(block);
        }
        block = legacyBossMapGift->mainBGAllocator_2c_.GetSignedAllocator();
        if (block)
        {
            legacyBossMapGift->mainBGAllocator_2c_.Destroy();
            legacyBossMapGift->pParentAllocator_0_->Free(block);
        }

        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        backgroundLoader->RemoveTask(legacyBossMapGift->modelLoadTaskId_130_);
        legacyBossMapGift->modelLoadTaskId_130_ = -1;
        backgroundLoader->RemoveTask(legacyBossMapGift->enemyAppearanceBGLoadTaskId_134_);
        legacyBossMapGift->enemyAppearanceBGLoadTaskId_134_ = -1;
        backgroundLoader->RemoveTask(legacyBossMapGift->scriptBGLoadTaskId_138_);
        legacyBossMapGift->scriptBGLoadTaskId_138_ = -1;

        ((BGLayer*)((BGLayer_0204b010*)&legacyBossMapGift->subBGLayer_40_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(&legacyBossMapGift->subBGLayer_40_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(&legacyBossMapGift->subBGLayer_40_))->UploadIndexBuffer((const void*)(0));
        ((BGLayer*)((BGLayer_02020cb8_3*)&legacyBossMapGift->subBGLayer_40_))->MaybeDestroy();
        ((BGLayer*)((BGLayer_0204b010*)&legacyBossMapGift->mainBGLayer_60_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(&legacyBossMapGift->mainBGLayer_60_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(&legacyBossMapGift->mainBGLayer_60_))->UploadIndexBuffer((const void*)(0));
        ((BGLayer*)((BGLayer_02020cb8_3*)&legacyBossMapGift->mainBGLayer_60_))->MaybeDestroy();

        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        Struct_ov003_0217c7a0* camera = (Struct_ov003_0217c7a0*)func_020100bc(gameState);
        camera->target_10_ = legacyBossMapGift->savedCameraTarget_144_;
        SetCameraOrbitFromArray_0202e694(camera, legacyBossMapGift->savedCameraOrbit_150_);
        EnableCameraFollow_020a2794(camera);
        RestoreSavedFollowCameraAngle_020a2744((char*)camera);
        func_ov003_0217c2a0(0);
        ClearGameObjectByIndex_0200fd48(gameState, 0xa0);
        legacyBossMapGift->isFinished_143_ = 1;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
