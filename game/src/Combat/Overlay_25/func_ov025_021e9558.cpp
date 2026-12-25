#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/LightingManager.h"
#include "World/Object3D.h"

struct Struct_02033fdc;
extern "C" void ResumeMovementUpdate_02033fdc(struct Struct_02033fdc* object);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);

struct Struct_ov025_021e9558 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
    char unknown_22_[0xe];
    struct Struct_ov025_021e9558* pNext_30_;
};

struct Struct_ov025_021e9558_2 {
    char unknown_0_[0x10];
    struct Struct_ov025_021e9558* pFirstActor_10_;
};

struct Struct_ov025_021e9558_3 {
#if defined(jpn)
    char unknown_0_[0x5b44];
#else
    char unknown1_0_[0x5954];
#endif
    Object3D unknown_5954_[2];
};

struct Struct_ov025_021e9558_4 {
    char unknown_0_[0x1c4];
    int flags_1c4_;
    char unknown_1c8_[0x582 - 0x1c8];
    unsigned char loadTaskCount_582_;
    char unknown_583_;
    unsigned short loadTaskIds_584_[8];
    char unknown_594_[0x880 - 0x594];
    int messageLoadTaskId_880_;
};

extern "C" Struct_ov025_021e9558_2* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void ReleaseBACTResourcesFromLevel_ov025_021e8bc4(struct Struct_ov025_021e9558_4* bactResources, int minResourceLevel);

extern unsigned int data_ov025_021ef990;
extern const char data_ov025_021ef8dc[];
extern char gSoundEffectManager_02108760[];

// USA: ReleaseBACTResources_ov025_021e9558
extern "C" ARM void ReleaseBACTResources_ov025_021e9558(struct Struct_ov025_021e9558_4* bactResources) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021e9558_3* battleScene = (Struct_ov025_021e9558_3*)GetBattleScene_ov000_02160130();
    Struct_ov025_021e9558_2* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    void* effectManager = GetEffectManager_02057924();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    for (int i = 0; i < bactResources->loadTaskCount_582_; i++) {
        backgroundLoader->RemoveTask(bactResources->loadTaskIds_584_[i]);
    }
    bactResources->loadTaskCount_582_ = 0;

    if (bactResources->messageLoadTaskId_880_ >= 0) {
        backgroundLoader->RemoveTask(bactResources->messageLoadTaskId_880_);
        bactResources->messageLoadTaskId_880_ = -1;
    }

    ReleaseBACTResourcesFromLevel_ov025_021e8bc4(bactResources, 0);

    for (unsigned int i = 0; i < data_ov025_021ef990; i++) {
        RemoveEffectResource_02057f00(effectManager, i + 100);
    }
    RemoveEffectResource_02057f00(effectManager, 4);
    RemoveEffectResource_02057f00(effectManager, 0x20);
    RemoveEffectResource_02057f00(effectManager, 0x21);
    RemoveEffectResource_02057f00(effectManager, 0x1b);
    RemoveEffectResource_02057f00(effectManager, 0x19);
    RemoveEffectResource_02057f00(effectManager, 0x1a);
    RemoveEffectResource_02057f00(effectManager, 0x1f);
    RemoveEffectResource_02057f00(effectManager, 0x21);
    RemoveEffectResource_02057f00(effectManager, 0x22);
    RemoveEffectResource_02057f00(effectManager, 0x23);
    RemoveEffectResource_02057f00(effectManager, 0x24);
    data_ov025_021ef990 = 0;

    for (Struct_ov025_021e9558* actor = action->pFirstActor_10_; actor != NULL; actor = actor->pNext_30_) {
        GameObject* actorCombatant = gameState->GetCombatantByIndex(actor->combatantIndex_20_);
        if (actorCombatant != NULL) {
            actorCombatant->obj3D_.DisableFlag(0x800);
            ResumeMovementUpdate_02033fdc((struct Struct_02033fdc*)actorCombatant);
        }
    }

    GameObject* weaponObject = gameState->GetGameObjectByIndex(200);
    if (weaponObject != NULL) {
        GameObject* equippedWeaponObject = gameState->GetGameObjectByIndex(weaponObject->obj3D_.unknown_2_ * 12 + 0x1c);
        if (equippedWeaponObject != NULL) {
            equippedWeaponObject->obj3D_.MakeVisible();
        }
        weaponObject->obj3D_.Detach();
        ClearGameObjectByIndex_0200fd48(gameState, 200);
    }

#if defined(jpn)
    char* battleSceneCursor = (char*)battleScene + 0xbf0;
    battleSceneCursor++;
#endif
    battleScene->unknown_5954_[0].MaybeSetRegularAnimation(data_ov025_021ef8dc, 1);
#if defined(jpn)
    ((Object3D*)(battleSceneCursor - 1 + 0x5000))->MaybeSetRegularAnimation(data_ov025_021ef8dc, 1);
#else
    battleScene->unknown_5954_[1].MaybeSetRegularAnimation(data_ov025_021ef8dc, 1);
#endif
    UnloadExtraSoundSet_0205ebec(gSoundEffectManager_02108760);
    LightingManager::GetInstance()->BeginFade(0x1000, 1000);
    bactResources->flags_1c4_ = 0;
}
