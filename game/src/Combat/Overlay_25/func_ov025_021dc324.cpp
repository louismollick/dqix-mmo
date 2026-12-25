#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include <GameState/GameState.h>

struct Struct_ov025_021dc324 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct Struct_ov025_021dc324_3 { char unknown_0_[0xe]; short combatantIndex_e_; char unknown_10_[0x10]; Struct_ov025_021dc324_3* pNext_20_; };
struct Struct_ov025_021dc324_4 { unsigned short actionId_0_; char unknown_2_[0xe]; Struct_ov025_021dc324* pFirstActor_10_; Struct_ov025_021dc324_3* pFirstTarget_14_; };
struct Struct_ov025_021dc324_5 {
    int unknown_0_;
    unsigned int id_4_0_:12, unknown_5_4_:20;
    char unknown_8_[12]; unsigned int unknown_14_0_:28, targetScope_17_4_:4;
};
struct Struct_ov025_021dc324_6 {
#if defined(jpn)
    char unknown_0_[0x800];
#else
    char unknown_0_[0xc00];
#endif
    char battleCamera_c00_[0x260]; unsigned char isActorTargetViewActive_e60_;
};
struct Struct_ov025_021dc324_7 { char unknown_0_[0x5ce]; short scriptDelay_5ce_; char unknown_5d0_[0xe78 - 0x2a8 - 0x5d0]; };
struct Struct_ov025_021dc324_9 {
    union {
#if defined(jpn)
        struct { char unknown_0_[0x394]; Struct_ov025_021dc324_6 battleSceneView_18_; };
#else
        struct { char unknown_0_[0x18]; Struct_ov025_021dc324_6 battleSceneView_18_; };
#endif
        struct {
#if defined(jpn)
            char unknown2_0_[0x218];
#else
            char unknown2_0_[0x29c];
#endif
            char* pBattle_29c_; char unknown_2a0_[8]; Struct_ov025_021dc324_7 bactResources_2a8_;
            unsigned char unknown_e78_; char unknown_e79_[0x33]; int step_eac_;
#if defined(jpn)
            char unknown_eb0_[0x5b44 - 0xe2c];
#else
            char unknown_eb0_[0x5954 - 0xeb0];
#endif
            Object3D unknown_5954_;
            Object3D unknown_5a00_; char unknown_5aac_[4]; char targetArrows_5ab0_[0x5c3a - 0x5ab0]; unsigned char remainingArrowCount_5c3a_;
        };
    };
};
struct Struct_ov025_021ef404 { int unknown_0_; int isTargetPending_4_; };
struct Struct_ov025_021dc324_2 { unsigned char isFacingDeferred_0_; char unknown_1_; unsigned short remainingWaitTime_2_; };
extern Struct_ov025_021ef404 data_ov025_021ef404;
extern "C" Struct_ov025_021dc324_2 _ZZ21inline_ov025_021dcf14vE1s;
extern "C" Struct_ov025_021dc324_4* GetCurrentBattleAction_ov000_02160f20(void*);
extern "C" int func_ov025_021ea46c(void*);
extern "C" int func_ov000_0216f0bc(void*);
extern "C" Struct_ov025_021dc324_5* FindActionData_02079e2c(char*, int);
extern "C" int IsAttackAction_ov000_02163690(int);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" void func_ov025_021df5e4(void*, int, int);
extern "C" int func_ov025_021df9f4(GameObject*);
extern "C" int func_0204936c(unsigned char*);
extern "C" void func_0204a030(unsigned char*, int);
extern "C" void FaceGameObject_02033920(GameObject*, int, int);
extern "C" void QueueActionOpeningMessage_ov025_021ea474(void*);
extern "C" void func_ov025_021eb6fc(void*, int);

// USA: PrepareActionTarget_ov025_021dc324
extern "C" ARM void PrepareActionTarget_ov025_021dc324(Struct_ov025_021dc324_9* battleScene) {
    GameState* gameState = GameState::GetInstance();
    char* battle = battleScene->pBattle_29c_;
    Struct_ov025_021dc324_6* battleSceneView;
    Struct_ov025_021dc324_4* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    battleSceneView = &battleScene->battleSceneView_18_;
    if (!func_ov025_021ea46c(&battleScene->bactResources_2a8_)) return;
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    Object3D* firstHiddenObject = &battleScene->unknown_5954_;
    Object3D* secondHiddenObject = &battleScene->unknown_5a00_;
    if (data_ov025_021ef404.isTargetPending_4_) {
        if (!func_ov000_0216f0bc(battleSceneView->battleCamera_c00_)) return;
        firstHiddenObject->MakeHidden();
        secondHiddenObject->MakeHidden();
        int isTargetSingledOut = 0;
        Struct_ov025_021dc324_5* actionData = FindActionData_02079e2c((char*)actionTables, (short)action->actionId_0_);
        if (IsAttackAction_ov000_02163690(action->actionId_0_)) isTargetSingledOut = 1;
        else if (actionData) {
            if (actionData->targetScope_17_4_ == 2) isTargetSingledOut = 1;
            if (actionData->id_4_0_ == 0xae) isTargetSingledOut = 1;
        }
        if (isTargetSingledOut && action->pFirstActor_10_ && action->pFirstTarget_14_) {
            int hasTargetArrows;
            int actorIndex = action->pFirstActor_10_->combatantIndex_20_;
            int targetIndex = action->pFirstTarget_14_->combatantIndex_e_;
            hasTargetArrows = 1;
            if (GetUnwinnableBattleKind_ov000_0215fc60(battle)) {
                if (actorIndex == 0) hasTargetArrows = 0;
            }
            if (!battleSceneView->isActorTargetViewActive_e60_) hasTargetArrows = 0;
            if (hasTargetArrows) {
                func_ov025_021df5e4(battleScene->targetArrows_5ab0_, actorIndex, targetIndex);
            }
            GameObject* targetCombatant = gameState->GetCombatantByIndex(targetIndex);
            if (func_ov025_021df9f4(targetCombatant)) {
                if (actionData->id_4_0_ == 0xae && func_0204936c((unsigned char*)targetCombatant)) return;
                if (_ZZ21inline_ov025_021dcf14vE1s.isFacingDeferred_0_) func_0204a030((unsigned char*)targetCombatant, actorIndex);
                else FaceGameObject_02033920(targetCombatant, actorIndex, 1);
            }
        }
        if (!battleScene->remainingArrowCount_5c3a_) battleScene->step_eac_ = 3;
        QueueActionOpeningMessage_ov025_021ea474(&battleScene->bactResources_2a8_);
        data_ov025_021ef404.isTargetPending_4_ = 0;
        _ZZ21inline_ov025_021dcf14vE1s.remainingWaitTime_2_ = 0;
    } else {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (_ZZ21inline_ov025_021dcf14vE1s.remainingWaitTime_2_ < deltaTime) {
            Struct_ov025_021dc324_3* target;
            GameState* waitGameState = GameState::GetInstance();
            target = action->pFirstTarget_14_;
            int isEveryTargetStill;
            while (target) {
                GameObject* waitingCombatant = waitGameState->GetCombatantByIndex(target->combatantIndex_e_);
                if (waitingCombatant && func_0204936c((unsigned char*)waitingCombatant)) { isEveryTargetStill = 0; goto readinessDone; }
                target = target->pNext_20_;
            }
            isEveryTargetStill = 1;
        readinessDone:
            if (isEveryTargetStill) battleScene->step_eac_ = 3;
        } else _ZZ21inline_ov025_021dcf14vE1s.remainingWaitTime_2_ -= deltaTime;
    }
    if (action->actionId_0_ == 0xdb) { battleScene->bactResources_2a8_.scriptDelay_5ce_ = 750; return; }
    func_ov025_021eb6fc(&battleScene->bactResources_2a8_, 0);
}
