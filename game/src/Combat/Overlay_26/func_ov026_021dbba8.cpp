#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov000_0217e870_2;
struct Struct_02010604;

struct Struct_020a212c_2 {
    char unknown_0_[0x4];
    Vector3i eye_4_;
    Vector3i target_10_;
    char unknown_1c_[0x54];
    Vector3i orbit_70_;
};

struct BattleScene_ov000_02160da0 {
#if defined(jpn)
    char unknown_0_[0x21c];
#else
    char unknown1_0_[0x2a0];
#endif

    Struct_ov000_0217e870_2* unknown_2a0_;
#if defined(jpn)
    char unknown_220_[0x76e4];
#else
    char unknown_2a4_[0x7470];
#endif

    short loadTaskId_7714_;
    char unknown_7716_[0x8];
    short loadTaskId_771e_;
    short loadTaskId_7720_;
    char unknown_7722_[0x2a];
    SafeAllocator unknown_774c_;
};

extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" int SetMotion_02033b88(Struct_02010604* object, int motion);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

extern "C" {
void* GetEffectManager_02057924();
void RemoveEffectResource_02057f00(void*, int);
Struct_020a212c_2* GetBattleCamera_ov000_02160f14(BattleScene_ov000_02160da0*);
void ResetBattleCamera_ov000_0216d370(Struct_020a212c_2*, int, int, int);
}

// USA: EndCoOpDeGraceIntro_ov026_021dbba8
extern "C" ARM void EndCoOpDeGraceIntro_ov026_021dbba8(BattleScene_ov000_02160da0* battleScene) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();

    RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x12);
    RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x1d);
    RemoveEffectResource_02057f00(GetEffectManager_02057924(), 0x1e);

    for (int i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->unknown_2a0_, i)) {
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
            if (partyMemberBase != NULL) {
                partyMemberBase->obj3D_.RemoveAnimationPackageByID(3);
                SetMotion_02033b88((Struct_02010604*)partyMemberBase, 0);
            }
        }
    }

    Struct_020a212c_2* camera = (Struct_020a212c_2*)func_020100bc(gameState);
    Struct_020a212c_2* battleCamera = GetBattleCamera_ov000_02160f14(battleScene);
    Vector3i orbit = camera->orbit_70_;
    ResetBattleCamera_ov000_0216d370(battleCamera, 1, 1, 1);
    battleCamera->target_10_ = camera->target_10_;
    SetCameraOrbitFromArray_0202e694(battleCamera, &orbit.x);
    battleCamera->eye_4_ = camera->eye_4_;
    SetCamera_020100c4(gameState, (int)GetBattleCamera_ov000_02160f14(battleScene));
    ClearGameObjectByIndex_0200fd48(gameState, 0xcf);

    backgroundLoader->RemoveTask(battleScene->loadTaskId_7714_);
    backgroundLoader->RemoveTask(battleScene->loadTaskId_771e_);
    backgroundLoader->RemoveTask(battleScene->loadTaskId_7720_);
    battleScene->loadTaskId_7714_ = battleScene->loadTaskId_771e_ = battleScene->loadTaskId_7720_ = -1;
    battleScene->unknown_774c_.Reset();
}
