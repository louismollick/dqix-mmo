#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Util/Random.h"

struct Struct_ov000_0215b5a0 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x22 - 0x18];
    unsigned short unknown_22_0_ : 14;
    unsigned short isBurnTensionPending_23_6_ : 1;
    unsigned short unknown_23_7_ : 1;
    unsigned char tensionStage_24_;
};

struct Struct_ov000_0215b5a0_2 {
    Random random_0_;
    char unknown_20_[0x8e00 - sizeof(Random)];
    unsigned char actorCount_8e00_;
    unsigned char targetCount_8e01_;
    unsigned char resultCount_8e02_;
    char unknown_8e03_[0x8e24 - 0x8e03];
    int actionCount_8e24_;
};

struct Struct_ov000_0215b5a0_3 { unsigned short actionId_0_; char unknown_2_[0xb - 2]; unsigned char flags_b_; };
struct Struct_ov000_0215b5a0_4 { char unknown_0_[0x1c]; short drainedCombatantIndex_1c_; short unknown_1e_; unsigned short combatantIndex_20_, currHP_22_, currMP_24_; char unknown_26_[0x30 - 0x26]; int pNext_30_; };
struct Struct_ov000_0215b5a0_5 { char unknown_0_[0xe]; short combatantIndices_e_[4]; char unknown_16_; unsigned char indexCount_17_; };
struct ActionResult_ov000_021584e8 { char unknown_0_[0x20]; int unknown_20_; };
struct BattleAction_ov000_0215440c { unsigned short unknown_0_; char unknown_2_[9 - 2]; unsigned char targetCount_9_; };

struct Struct_02010088;
extern "C" Struct_ov000_0215b5a0_5* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject*);
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" int func_ov000_02156038(GameObject*);
extern "C" int IsInactive_ov000_02156050(GameObject*);
extern "C" int CanRaiseTension_020881c4(unsigned char*);
extern "C" Struct_ov000_0215b5a0_3* GetNextBattleAction_ov000_0215e9d8(void*);
extern "C" void InitBattleAction_ov000_02160030(void*);
extern "C" Struct_ov000_0215b5a0_4* GetNextActionActor_ov000_0215e918(void*);
extern "C" Struct_ov000_0215b5a0_5* GetNextActionTarget_ov000_0215e938(void*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" void SetSuperHighTension_02088150(void*);
extern "C" void SetTension_02088220(void*, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*, void*, int);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
struct BattleAction_ov000_0215767c_7; struct ActionActor_ov000_0215767c_6; struct BattleAction_ov000_0215767c_5; struct ActionTarget_ov000_0215767c_4;
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*, ActionActor_ov000_0215767c_6*);
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern "C" void SetActionResult_ov000_0215ccbc(int, ActionResult_ov000_021584e8*, GameObject*, short, short, short, unsigned long long, unsigned char);
extern "C" ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void*);
extern "C" int IsActionResultFlagSet_ov000_02159f18(void*, unsigned long long, int);

static inline Struct_ov000_0215b5a0* inline_ov000_0215b5a0(GameObject* arg0) { return (Struct_ov000_0215b5a0*)arg0->currentStats_; }
static inline short inline_ov000_021584e8(GameObject* arg0) { return arg0->currentStats_->primaryStats.currHP; }
static inline short inline_ov000_021584e8_2(GameObject* arg0) { return arg0->currentStats_->primaryStats.currMP; }
static inline bool inline_ov000_021537b8(short arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: RaiseFeelTheBurnTension_ov000_0215b5a0
extern "C" ARM void RaiseFeelTheBurnTension_ov000_0215b5a0(Struct_ov000_0215b5a0_2* battle, BattleAction_ov000_0215440c* action) {
    short targetIndices[8] = {-1};
    static const int sSleepChance[4] = {100, 50, 25, 25};
    short targetCount = 0;
    for (int i = 0; i < action->targetCount_9_; i++) {
        Struct_ov000_0215b5a0_5* target = GetActionTarget_ov000_021600f8(action, i);
        if (!target) continue;
        short targetIndex = target->combatantIndices_e_[(signed char)(target->indexCount_17_ - 1)];
        bool isListed = false;
        for (int j = 0; j < targetCount; j++) {
            if (targetIndex == targetIndices[j]) { isListed = true; break; }
        }
        if (!isListed) targetIndices[targetCount++] = targetIndex;
    }
    for (int i = 0; i < targetCount; i++) {
        Struct_ov000_0215b5a0_3* newAction; Struct_ov000_0215b5a0_4* newActor; Struct_ov000_0215b5a0_5* newTarget; ActionResult_ov000_021584e8* newResult;
        GameState* gameState = GameState::GetInstance();
        short combatantIndex = targetIndices[i];
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
        if (!combatant) continue;
        if (!inline_ov000_0215b5a0(combatant)->isBurnTensionPending_23_6_) continue;
        inline_ov000_0215b5a0(combatant)->isBurnTensionPending_23_6_ = 0;
        if (IsDead_02010088((Struct_02010088*)combatant)) continue;
        if (HasLeftBattle_ov000_02153c0c(combatant)) continue;
        if (IsAsleep_020882f8((unsigned char*)combatant->currentStats_)) continue;
        if (func_ov000_02156038(combatant)) continue;
        if (IsInactive_ov000_02156050(combatant)) continue;
        if (inline_ov000_0215b5a0(combatant)->statusFlags_14_ & 0x1000000) continue;
        if (!CanRaiseTension_020881c4((unsigned char*)combatant->currentStats_)) continue;
        int tensionStage = inline_ov000_0215b5a0(combatant)->tensionStage_24_;
        if (NextRandomMax(&battle->random_0_, 100) >= sSleepChance[tensionStage]) continue;

        newAction = GetNextBattleAction_ov000_0215e9d8(battle);
        if (!newAction) continue;
        InitBattleAction_ov000_02160030(newAction);
        newActor = GetNextActionActor_ov000_0215e918(battle);
        if (!newActor) continue;
        memset(newActor, 0, 0x30); newActor->drainedCombatantIndex_1c_ = -1; newActor->pNext_30_ = 0;
        newTarget = GetNextActionTarget_ov000_0215e938(battle);
        if (!newTarget) continue;
        InitActionTarget_ov000_02157cdc(newTarget);
        newResult = GetNextActionResult_ov000_0215e958(battle);
        if (!newResult) continue;
        memset(newResult, 0, 0x20); newResult->unknown_20_ = 0;
        newAction->actionId_0_ = 0x3a0;
        unsigned long long resultFlags = 0;
        resultFlags |= 1ULL << 36;
        if (tensionStage + 1 >= 4) {
            SetSuperHighTension_02088150(combatant->currentStats_);
            resultFlags |= 1ULL << 7;
        } else {
            SetTension_02088220(combatant->currentStats_, tensionStage + 1);
        }
        int messageId = 0;
        switch (tensionStage + 1) {
        case 1: messageId = 0x31; break;
        case 2: messageId = 0x32; break;
        case 3: messageId = 0x33; break;
        case 4: messageId = 0x34; break;
        }
        newActor->combatantIndex_20_ = targetIndices[i];
        newActor->currHP_22_ = combatant->currentStats_->primaryStats.currHP;
        newActor->currMP_24_ = combatant->currentStats_->primaryStats.currMP;
        {
            short currMP = inline_ov000_021584e8_2(combatant);
            short currHP = inline_ov000_021584e8(combatant);
            SetActionResult_ov000_0215ccbc((int)battle, newResult, combatant, tensionStage + 1, currHP, currMP, resultFlags, 0);
        }
        AddActionResultMessage_ov000_0215a88c(battle, newResult, messageId);
        newTarget->combatantIndices_e_[0] = targetIndices[i];
        newTarget->indexCount_17_ = 1;
        AppendTargetResult_ov000_0215ffc4(newTarget, newResult, 0);
        AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)newAction, (ActionActor_ov000_0215767c_6*)newActor);
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)newAction, (ActionTarget_ov000_0215767c_4*)newTarget);
        newAction->flags_b_ |= 4;
        battle->actionCount_8e24_++; battle->actorCount_8e00_++; battle->targetCount_8e01_++; battle->resultCount_8e02_++;

        if (!IsActionResultFlagSet_ov000_02159f18(battle, resultFlags, 7)) continue;
        newAction = GetNextBattleAction_ov000_0215e9d8(battle);
        if (!newAction) continue;
        InitBattleAction_ov000_02160030(newAction);
        newActor = GetNextActionActor_ov000_0215e918(battle);
        if (!newActor) continue;
        memset(newActor, 0, 0x30); newActor->drainedCombatantIndex_1c_ = -1; newActor->pNext_30_ = 0;
        newTarget = GetNextActionTarget_ov000_0215e938(battle);
        if (!newTarget) continue;
        InitActionTarget_ov000_02157cdc(newTarget);
        newResult = GetNextActionResult_ov000_0215e958(battle);
        if (!newResult) continue;
        memset(newResult, 0, 0x20); newResult->unknown_20_ = 0;
        int isPartyMember = inline_ov000_021537b8(combatantIndex);
        newAction->actionId_0_ = isPartyMember ? 0x39c : 0x39d;
        newActor->combatantIndex_20_ = targetIndices[i];
        newActor->currHP_22_ = combatant->currentStats_->primaryStats.currHP;
        newActor->currMP_24_ = combatant->currentStats_->primaryStats.currMP;
        newAction->flags_b_ |= 4;
        {
            short secondMP = inline_ov000_021584e8_2(combatant);
            short secondHP = inline_ov000_021584e8(combatant);
            SetActionResult_ov000_0215ccbc((int)battle, newResult, combatant, 0, secondHP, secondMP, 0, 0);
        }
        AddActionResultMessage_ov000_0215a88c(battle, newResult, 0x35);
        newTarget->combatantIndices_e_[0] = targetIndices[i];
        newTarget->indexCount_17_ = 1;
        AppendTargetResult_ov000_0215ffc4(newTarget, newResult, 0);
        battle->resultCount_8e02_++;
        AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)newAction, (ActionActor_ov000_0215767c_6*)newActor);
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)newAction, (ActionTarget_ov000_0215767c_4*)newTarget);
        battle->actionCount_8e24_++; battle->actorCount_8e00_++; battle->targetCount_8e01_++; battle->resultCount_8e02_++;
    }
}
