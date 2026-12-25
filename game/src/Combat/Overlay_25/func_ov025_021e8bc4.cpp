#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void* GetEffectManager_02057924(void);
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
struct Struct_ov001_0215bcc0;
struct Struct_0208f410;

struct Struct_ov025_021e8bc4 {
    unsigned char recordType_0_;
    unsigned char resourceLevel_1_;
    unsigned short objectIndex_2_;
    unsigned short resourceId_4_;
    struct Struct_ov025_021e8bc4* pNext_8_;
};
struct Struct_ov025_021e8bc4_2 {
    char unknown_0_[0x1d8];
    struct Struct_ov025_021e8bc4* pFirstRecord_1d8_;
};

// USA: ReleaseBACTResourcesFromLevel_ov025_021e8bc4
extern "C" ARM void ReleaseBACTResourcesFromLevel_ov025_021e8bc4(struct Struct_ov025_021e8bc4_2* bactResources, int minResourceLevel) {
    if (!bactResources->pFirstRecord_1d8_) return;

    GameState* gameState = GameState::GetInstance();
    void* effectManager = GetEffectManager_02057924();
    func_020100bc(gameState);

    struct Struct_ov025_021e8bc4* record = bactResources->pFirstRecord_1d8_;
    while (record != 0 && minResourceLevel <= record->resourceLevel_1_) {
        switch (record->recordType_0_) {
        case 0: {
            GameObject* animatedObject = gameState->GetGameObjectByIndex(record->objectIndex_2_);
            if (animatedObject) {
                char* currentAnimationName = *(char**)((char*)animatedObject + 0x14);
                char animationName[0x28];
                if (currentAnimationName) strcpy(animationName, currentAnimationName);
                unsigned char animationFlags = animatedObject->obj3D_.animationFlags_;
                unsigned int animationTime = animatedObject->obj3D_.animationTime_;
                ((Object3D*)((struct Struct_ov001_0215bcc0*)animatedObject))->RemoveAnimationPackageByID(record->resourceId_4_);
                animatedObject->obj3D_.MaybeSetRegularAnimation((char const*)animationName, animationFlags);
                ((Object3D*)((struct Struct_0208f410*)animatedObject))->SetCurrentAnimationTime(animationTime);
            }
            break;
        }
        case 1:
            RemoveEffectResource_02057f00(effectManager, record->resourceId_4_);
            break;
        case 3:
            SetCamera_020100c4(gameState, (int)GetBattleCamera_ov000_02160f14(GetBattleScene_ov000_02160130()));
            break;
        case 4: {
            GameObject* spawnedObject = gameState->GetGameObjectByIndex(record->objectIndex_2_);
            if (spawnedObject) {
                ((Object3D*)((unsigned char*)spawnedObject))->Destroy();
                ClearGameObjectByIndex_0200fd48(gameState, record->objectIndex_2_);
            }
            break;
        }
        default:
            break;
        }
        record = record->pNext_8_;
    }
    bactResources->pFirstRecord_1d8_ = record;
}
