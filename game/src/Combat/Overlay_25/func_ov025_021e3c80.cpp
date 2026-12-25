#include <globaldefs.h>
#include "GameState/GameState.h"

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct BattleAction_ov000_0215440c { char unknown_0_[9]; unsigned char targetCount_9_; };
struct ActionTarget_ov000_021600f8 { char unknown_0_[0xe]; short unknown_e_; };

struct Struct_ov025_021e3c80 {
    char unknown_0_[8];
    unsigned short viewKind_8_;
    unsigned char offsetMode_a_;
    float offsetX_c_;
    float unknown_10_;
    float unknown_14_;
};

struct Struct_ov025_021ef988_8 {
#if defined(jpn)
    char unknown_0_[4];
    char* pBACTState_c_;
    char unknown_8_[0xc - 0x8];
#else
    char unknown1_0_[0xc];
    char* pBACTState_c_;
    char unknown_10_[0x1c - 0x10];
#endif
    unsigned int flags_1c_;
};
extern Struct_ov025_021ef988_8 data_ov025_021ef988;

extern "C" void* GetBattleScene_ov000_02160130();
extern "C" char* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);
extern "C" void ApplyPendingCombatantUpdates_ov025_021eb8e8(char* state);
extern "C" void AimBattleCameraAtLineup_ov000_0216d600(char* camera, int isEnemyLineup, int isWideAngle, int eyeOffsetMode, float eyeOffsetX, float eyeOffsetY, float eyeOffsetZ, unsigned char isPresetUsed);
extern "C" void func_ov000_0216d90c(char* arg0, int arg1);
extern "C" void func_ov025_021eba60(char* arg0);
extern "C" void AimBattleCameraBetweenCombatants_ov000_0216da34(char* camera, int actorIndex, int targetIndex);
extern "C" struct Random* func_ov000_02160ef8(unsigned char* arg0);
extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" void AimBattleCameraAtObjects_ov000_0216dbf0(char* camera, int* objectIndices, int objectCount, short isHighView);
extern "C" void func_ov000_0216de00(char* arg0, int arg1, int arg2);
extern "C" void AimBattleCameraAtCombatant_ov000_0216df00(char* camera, int combatantIndex, int isReframeForced, float partyTargetDrop, float partyDistanceScale);
extern "C" short GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void AimBattleCameraAtTargets_ov000_0216e250(char* camera, int* targetIndices, int targetCount);
extern "C" void ResetBattleCamera_ov000_0216d370(char* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void func_ov000_0216f2b8(char* arg0);

// USA: RunBACTSetCameraViewCommand_ov025_021e3c80
extern "C" ARM int RunBACTSetCameraViewCommand_ov025_021e3c80(Struct_ov025_021e3c80* command, BattleAction_ov000_0215440c_2* action) {
    int objectIndices[12];
    int targetIndices[8];
    unsigned char* battleScene = (unsigned char*)GetBattleScene_ov000_02160130();
    char* battleCamera = GetBattleCamera_ov000_02160f14(battleScene);
    char* state = data_ov025_021ef988.pBACTState_c_;
    ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094(action, 0);
    ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
    if (*(unsigned int*)(state + 0x1c4) & 0x40) {
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 1);
        *(unsigned int*)(state + 0x1c4) &= ~0x40;
    }
    battleCamera[0x221] = 1;
    int isCameraSetByScript = 0;
    ApplyPendingCombatantUpdates_ov025_021eb8e8(state);
    switch (command->viewKind_8_) {
    case 0:
        isCameraSetByScript = 1;
        AimBattleCameraAtLineup_ov000_0216d600(battleCamera, 1, 0, 0, 0.0f, 0.0f, 0.0f, 0);
        break;
    case 15:
        isCameraSetByScript = 1;
        AimBattleCameraAtLineup_ov000_0216d600(battleCamera, 1, 1, 0, 0.0f, 0.0f, 0.0f, 0);
        break;
    case 1:
        if (actor == 0) return 1;
        func_ov000_0216d90c(battleCamera, actor->combatantIndex_20_);
        func_ov025_021eba60(state);
        break;
    case 2:
        if (actor == 0 || target == 0) return 1;
        AimBattleCameraBetweenCombatants_ov000_0216da34(battleCamera, actor->combatantIndex_20_, target->unknown_e_);
        break;
    case 3:
    case 11: {
        struct Random* battle = func_ov000_02160ef8(battleScene);
        int objectCount = CollectObjectIndicesBySelector_ov000_021820bc(battle, (int)action, 0x33, (int)objectIndices);
        AimBattleCameraAtObjects_ov000_0216dbf0(battleCamera, objectIndices, objectCount, command->viewKind_8_ == 11);
        isCameraSetByScript = 1;
        break;
    }
    case 4:
        if (actor == 0 || target == 0) return 1;
        func_ov000_0216de00(battleCamera, actor->combatantIndex_20_, target->unknown_e_);
        isCameraSetByScript = 1;
        break;
    case 5:
    case 13: {
        if (actor == 0) return 1;
        if (command->viewKind_8_ == 13) isCameraSetByScript = 1;
        float distanceScale = command->unknown_14_;
        float targetHeightScale = command->unknown_10_;
        AimBattleCameraAtCombatant_ov000_0216df00(battleCamera, actor->combatantIndex_20_, isCameraSetByScript, targetHeightScale, distanceScale);
        func_ov025_021eba60(state);
        isCameraSetByScript = 1;
        break;
    }
    case 6:
    case 14: {
        if (target == 0) return 1;
        if (command->viewKind_8_ == 14) isCameraSetByScript = 1;
        float distanceScale = command->unknown_14_;
        float targetHeightScale = command->unknown_10_;
        AimBattleCameraAtCombatant_ov000_0216df00(battleCamera, target->unknown_e_, isCameraSetByScript, targetHeightScale, distanceScale);
        func_ov025_021eba60(state);
        isCameraSetByScript = 1;
        break;
    }
    case 12: {
        if (target == 0) return 1;
        short latestTargetIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
        void* currentBattleScene = GetBattleScene_ov000_02160130();
        if (currentBattleScene != 0) {
            SetObjectsVisibleBySelector_ov000_021626a0(currentBattleScene, 4, 0);
        }
        GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(latestTargetIndex);
        if (combatant != 0) {
            combatant->obj3D_.MakeVisible();
        }
        AimBattleCameraAtCombatant_ov000_0216df00(battleCamera, latestTargetIndex, 0, 0.0f, 1.8f);
        isCameraSetByScript = 1;
        break;
    }
    case 7: {
        int targetCount = ((BattleAction_ov000_0215440c*)action)->targetCount_9_;
        for (int i = 0; i < targetCount; i++) {
            ActionTarget_ov000_021600f8* listedTarget = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, i);
            if (listedTarget != 0) {
                targetIndices[i] = listedTarget->unknown_e_;
            }
        }
        AimBattleCameraAtTargets_ov000_0216e250(battleCamera, targetIndices, targetCount);
        isCameraSetByScript = 1;
        break;
    }
    case 8: {
        if (actor == 0) return 1;
        int isActorEnemy = actor->combatantIndex_20_ > 3 ? 1 : 0;
        unsigned char viewSide = isActorEnemy ? 1 : 0;
        AimBattleCameraAtLineup_ov000_0216d600(battleCamera, viewSide, 0, command->offsetMode_a_, command->offsetX_c_, command->unknown_10_, command->unknown_14_, 0);
        isCameraSetByScript = 1;
        break;
    }
    case 9: {
        if (target == 0) return 1;
        int isTargetPartyMember = 0;
        if (target->unknown_e_ >= 0 && target->unknown_e_ <= 3) isTargetPartyMember = 1;
        unsigned char viewSide = isTargetPartyMember ? 0 : 1;
        AimBattleCameraAtLineup_ov000_0216d600(battleCamera, viewSide, 0, command->offsetMode_a_, command->offsetX_c_, command->unknown_10_, command->unknown_14_, 0);
        isCameraSetByScript = 1;
        break;
    }
    case 10:
        ResetBattleCamera_ov000_0216d370(battleCamera, 0, 0, 0);
        break;
    }
    if (battleScene != 0 && isCameraSetByScript) {
#if defined(jpn)
        enum { Enum_ov025_021e3c80_28629 = 0x71c5 };
#else
        enum { Enum_ov025_021e3c80_28629 = 0x6fd5 };
#endif
        battleScene[Enum_ov025_021e3c80_28629] = 1;
    }
    data_ov025_021ef988.flags_1c_ |= 8;
    *(int*)(data_ov025_021ef988.pBACTState_c_ + 0x224) = 0;
    func_ov000_0216f2b8(battleCamera);
    return 1;
}
