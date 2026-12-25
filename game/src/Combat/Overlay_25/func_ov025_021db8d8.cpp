#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

struct Struct_ov000_02169b04;
struct Struct_ov000_02169b54;
struct BattleAction_ov000_0215440c_2;
struct BattleScene_ov000_02163a7c;

struct Struct_ov000_02169b04_2 {
    char unknown_0_[8];
    unsigned short shotKind_8_;
};

struct Struct_ov025_021db8d8 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct Struct_ov025_021db8d8_2 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
};

struct Struct_ov025_021db8d8_3 {
    char unknown_0_[0x10];
    struct Struct_ov025_021db8d8* pFirstActor_10_;
    struct Struct_ov025_021db8d8_2* pFirstTarget_14_;
};

struct Struct_ov025_021db8d8_4 {
    unsigned char unknown_0_0_ : 2;
    unsigned char hasPlannedPaths_0_2_ : 1;
    unsigned char unknown_0_3_ : 5;
};

struct Struct_ov025_021db8d8_5 {
#if defined(jpn)
    char unknown_0_[0x800];
    char battleCamera_c00_[0xa7c - 0x800];
#else
    char unknown1_0_[0xc00];
    char battleCamera_c00_[0xe7c - 0xc00];
#endif
    struct Struct_ov025_021db8d8_3* pAction_e7c_;
};

struct Struct_ov025_021db8d8_6 {
#if defined(jpn)
    char unknown1_0_[0x218];
    void* pBattle_29c_;
    char unknown_21c_[0x224 - 0x21c];
    struct Struct_ov000_02169b04* pBACTEntry_2a8_;
    char unknown_228_[0x3e8 - 0x228];
    unsigned int flags_46c_;
    char unknown_3ec_[0x7f2 - 0x3ec];
    unsigned short scriptDelay_876_;
    char unknown_7f4_[0xe28 - 0x7f4];
    int step_eac_;
    char unknown_e2c_[0x57c8 - 0xe2c];
    int actionIndex_55d8_;
    char unknown_57cc_[0x5b41 - 0x57cc];
    struct Struct_ov025_021db8d8_4 stagingFlags_5951_;
#else
    char unknown_0_[0x29c];
    void* pBattle_29c_;
    char unknown_2a0_[0x2a8 - 0x2a0];
    struct Struct_ov000_02169b04* pBACTEntry_2a8_;
    char unknown_2ac_[0x46c - 0x2ac];
    unsigned int flags_46c_;
    char unknown_470_[0x876 - 0x470];
    unsigned short scriptDelay_876_;
    char unknown_878_[0xeac - 0x878];
    int step_eac_;
    char unknown_eb0_[0x55d8 - 0xeb0];
    int actionIndex_55d8_;
    char unknown_55dc_[0x5951 - 0x55dc];
    struct Struct_ov025_021db8d8_4 stagingFlags_5951_;
#endif
};

extern "C" struct Struct_ov025_021db8d8_3* GetCurrentBattleAction_ov000_02160f20(void*);
extern "C" void* func_ov000_02160f60(void*);
extern "C" unsigned int GetCombatantPathCellCount_02049444(unsigned char*);
extern "C" int GetCombatantReservedCell_020493ec(unsigned char*);
extern "C" int GetCombatantDestinationCell_020493c8(unsigned char*);
extern "C" void SetCombatantReservedCell_020493dc(unsigned char*, unsigned char);
extern "C" void SetCombatantCell_02049390(unsigned char*, unsigned char);
extern "C" struct Struct_ov000_02169b04_2* func_ov000_02169b04(struct Struct_ov000_02169b04*, int);
extern "C" struct Struct_ov000_02169b04_2* func_ov000_02169b54(struct Struct_ov000_02169b54*, int);
extern "C" struct Struct_ov025_021db8d8* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2*, int);
extern "C" void MoveAllCombatantsToCellPositions_ov000_02167dd8(unsigned char*);
extern "C" void SetCombatantsOpaque_ov000_02163a7c(struct BattleScene_ov000_02163a7c*);
extern "C" int func_ov025_021dfa9c(void* arg0, void* arg1);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);
extern "C" int CollectCombatantIndices_ov000_02153e40(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" void PlaceCombatantOnCell_02048cf0(GameObject* combatant, int isCurrentCellKept);
extern "C" void StartActorTargetCamera_ov000_0216e678(void* camera, int actorIndex, int targetIndex, int isSnapSkipped, int isOrbitRandomized);
extern "C" void UpdateBattleCamera_ov000_0216d464(void* camera);
extern "C" void func_02048e2c(GameObject* arg0);
extern "C" void func_ov025_021dc220(void* arg0);
extern "C" void func_ov025_021eb7fc(void* arg0);

#if defined(jpn)
#define SUB_021db8d8 0x394
#else
#define SUB_021db8d8 0x18
#endif

// USA: StageBattleAction_ov025_021db8d8
extern "C" ARM void StageBattleAction_ov025_021db8d8(struct Struct_ov025_021db8d8_6* battleScene) {
    int distance;
    struct Struct_ov000_02169b04_2* resetDisplaysCommand;
    GameState* gameState;
    void* battle;
    int actorIndex;
    int isCameraCommandChecked;
    struct Struct_ov000_02169b04_2* queueDisplaysCommand;
    int isRepositionNeeded;
    GameState* pathCheckGameState;
    int placedCombatantCount;
    int destinationCell;
    int reservedCell;
    GameState* placementGameState;
    struct Struct_ov000_02169b04* bactEntry;
    gameState = GameState::GetInstance();
    battle = battleScene->pBattle_29c_;
    struct Struct_ov025_021db8d8_5* battleSceneView = (struct Struct_ov025_021db8d8_5*)((char*)battleScene + SUB_021db8d8);
    struct Struct_ov025_021db8d8_3* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    actorIndex = -1;
    if (action->pFirstActor_10_) {
        actorIndex = action->pFirstActor_10_->combatantIndex_20_;
    }
    GameObject* actorCombatant = gameState->GetCombatantByIndex(actorIndex);
    int targetIndex = -1;
    if (action->pFirstTarget_14_) {
        targetIndex = action->pFirstTarget_14_->combatantIndex_e_;
    }
    int hasActorPath = 0;
    if (actorCombatant && GetCombatantPathCellCount_02049444((unsigned char*)actorCombatant)) {
        hasActorPath = 1;
    }
    int isCameraScripted = 0;
    bactEntry = battleScene->pBACTEntry_2a8_;
    if (bactEntry) {
        struct Struct_ov000_02169b04_2* shotCommand = func_ov000_02169b04(bactEntry, 0xc);
        isCameraCommandChecked = 1;
        resetDisplaysCommand = func_ov000_02169b04(bactEntry, 0x3d);
        queueDisplaysCommand = func_ov000_02169b04(bactEntry, 7);
        if (shotCommand && ((resetDisplaysCommand && shotCommand == func_ov000_02169b54((struct Struct_ov000_02169b54*)resetDisplaysCommand, 0xc)) ||
                     (queueDisplaysCommand && shotCommand == func_ov000_02169b54((struct Struct_ov000_02169b54*)queueDisplaysCommand, 0xc)))) {
            isCameraCommandChecked = 0;
        }
        if (isCameraCommandChecked) {
            if (shotCommand && shotCommand->shotKind_8_ != 0xa) {
                isCameraScripted = 1;
            } else if (func_ov000_02169b04(bactEntry, 0x20)) {
                isCameraScripted = 1;
            } else if (func_ov000_02169b04(bactEntry, 0x22)) {
                isCameraScripted = 1;
            }
        }
    }
    if (func_ov025_021dfa9c(battleScene, battleScene->pBattle_29c_)) {
        hasActorPath = 0;
        isCameraScripted = 1;
    }
    int isCameraFramed = 0;
    if (hasActorPath || !isCameraScripted) {
        SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 1);
        isRepositionNeeded = 0;
        GameObject* targetCombatant = gameState->GetCombatantByIndex(targetIndex);
        if (targetCombatant && GetCombatantReservedCell_020493ec((unsigned char*)targetCombatant) != 0xff) {
            void* previousAction = func_ov000_02160f60(battleScene);
            if (previousAction) {
                struct Struct_ov025_021db8d8* previousActor = GetActionActor_ov000_02160094((struct BattleAction_ov000_0215440c_2*)previousAction, 0);
                if (previousActor && previousActor->combatantIndex_20_ == targetIndex) {
                    isRepositionNeeded = 1;
                }
            }
        }
        if (actorCombatant && targetCombatant) {
            Vector3fix actorPosition = actorCombatant->obj3D_.position_;
            Vector3fix targetPosition = targetCombatant->obj3D_.position_;
            distance = Vector3fix_Distance(&actorPosition, &targetPosition);
            if (distance < (actorCombatant->obj3D_.GetRadius() + targetCombatant->obj3D_.GetRadius()) >> 1) {
                isRepositionNeeded = 1;
            }
        }
        if (battleScene->actionIndex_55d8_ != 0) {
            pathCheckGameState = GameState::GetInstance();
            short combatantIndices[12];
            int combatantCount = CollectCombatantIndices_ov000_02153e40(battle, combatantIndices, 12, 0);
            int hasLongPath;
            for (int i = 0; i < combatantCount; i++) {
                GameObject* combatant = pathCheckGameState->GetCombatantByIndex(combatantIndices[i]);
                if (combatant && GetCombatantPathCellCount_02049444((unsigned char*)combatant) >= 5) {
                    hasLongPath = 1;
                    goto checked;
                }
            }
            hasLongPath = 0;
        checked:
            if (!hasLongPath && !isRepositionNeeded) {
                goto quiet;
            }
        }
        {
            int i;
            placementGameState = GameState::GetInstance();
            int placedActorIndex = -1;
            if (action->pFirstActor_10_) {
                placedActorIndex = action->pFirstActor_10_->combatantIndex_20_;
            }
            GameObject* placedActor = placementGameState->GetCombatantByIndex(placedActorIndex);
            int placedTargetIndex = -1;
            if (action->pFirstTarget_14_) {
                placedTargetIndex = action->pFirstTarget_14_->combatantIndex_e_;
            }
            destinationCell = reservedCell = 0xff;
            if (placedActor) {
                reservedCell = GetCombatantReservedCell_020493ec((unsigned char*)placedActor);
                destinationCell = GetCombatantDestinationCell_020493c8((unsigned char*)placedActor);
            }
            short combatantIndices[12];
            placedCombatantCount = CollectCombatantIndices_ov000_02153e40(battle, combatantIndices, 12, 0);
            for (i = 0; i < placedCombatantCount; i++) {
                GameObject* combatant = placementGameState->GetCombatantByIndex(combatantIndices[i]);
                if (combatant) {
                    PlaceCombatantOnCell_02048cf0(combatant, placedTargetIndex == combatantIndices[i]);
                }
            }
            if (placedActor) {
                SetCombatantReservedCell_020493dc((unsigned char*)placedActor, reservedCell);
                if (reservedCell != 0xff && destinationCell != 0xff) {
                    SetCombatantCell_02049390((unsigned char*)placedActor, destinationCell);
                }
            }
            MoveAllCombatantsToCellPositions_ov000_02167dd8((unsigned char*)battleScene);
            battleSceneView->pAction_e7c_ = action;
            StartActorTargetCamera_ov000_0216e678(battleSceneView->battleCamera_c00_, actorIndex, targetIndex, 0, 1);
            SetCombatantsOpaque_ov000_02163a7c((struct BattleScene_ov000_02163a7c*)battleScene);
            battleScene->stagingFlags_5951_.hasPlannedPaths_0_2_ = 0;
            hasActorPath = 0;
            if (isCameraScripted) {
                battleScene->scriptDelay_876_ = 0x1f4;
            }
            goto shown;
        }
    quiet:
        battleSceneView->pAction_e7c_ = action;
        StartActorTargetCamera_ov000_0216e678(battleSceneView->battleCamera_c00_, actorIndex, targetIndex, 0, 0);
        MoveAllCombatantsToCellPositions_ov000_02167dd8((unsigned char*)battleScene);
    shown:
        isCameraFramed = 1;
        UpdateBattleCamera_ov000_0216d464(battleSceneView->battleCamera_c00_);
    }
    if (battleScene->stagingFlags_5951_.hasPlannedPaths_0_2_ && isCameraScripted) {
        battleScene->flags_46c_ |= 0x40;
    }
    if (hasActorPath || (battleScene->stagingFlags_5951_.hasPlannedPaths_0_2_ && !isCameraScripted)) {
        int i;
        int combatantCount;
        GameState* pathGameState = GameState::GetInstance();
        short combatantIndices[12];
        combatantCount = CollectCombatantIndices_ov000_02153e40(battle, combatantIndices, 12, 0);
        for (i = 0; i < combatantCount; i++) {
            GameObject* combatant = pathGameState->GetCombatantByIndex(combatantIndices[i]);
            if (combatant) {
                func_02048e2c(combatant);
            }
        }
        if (hasActorPath) {
            battleScene->step_eac_ = 2;
        } else {
            func_ov025_021dc220(battleScene);
        }
    } else {
        func_ov025_021dc220(battleScene);
    }
    if (isCameraFramed) {
        func_ov025_021eb7fc(&battleScene->pBACTEntry_2a8_);
    }
}
