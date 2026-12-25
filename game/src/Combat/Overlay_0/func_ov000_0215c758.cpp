#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8 {
    unsigned long long unknown_0_;
};

struct Struct_ov000_0215767c {
    char unknown_0_[0x20];
    unsigned int firstMessageId_20_0_ : 10;
    unsigned int unknown_21_2_ : 10;
    unsigned int thirdMessageId_22_4_ : 10;
    char unknown_24_[0x28 - 0x24];
    unsigned int deathMessageId_28_0_ : 10;
};

struct Struct_ov000_0215767c_8 {
    char unknown_0_[0x1c];
    short drainedCombatantIndex_1c_;
    short unknown_1e_;
    unsigned short unknown_20_;
    unsigned short unknown_22_;
    unsigned short currMP_24_;
    char unknown_26_[0x30 - 0x26];
    int pNext_30_;
};

struct Struct_ov000_0215767c_9 {
    char unknown_0_[0xe];
    short unknown_e_;
    char unknown_10_[0x17 - 0x10];
    unsigned char indexCount_17_;
};

struct Struct_ov000_0215767c_10 {
    unsigned short unknown_0_;
    char unknown_2_[0x18 - 2];
    unsigned short messageId_18_;
};

struct Struct_ov000_0215767c_2 {
    char unknown_0_[0x8e00];
    unsigned char unknown_8e00_;
    unsigned char unknown_8e01_;
    unsigned char resultCount_8e02_;
    char unknown_8e03_[0x8e24 - 0x8e03];
    int unknown_8e24_;
};

extern "C" Struct_ov000_0215767c_10* GetNextBattleAction_ov000_0215e9d8(void* battle);
extern "C" Struct_ov000_0215767c_8* GetNextActionActor_ov000_0215e918(void* battle);
extern "C" Struct_ov000_0215767c_9* GetNextActionTarget_ov000_0215e938(void* battle);
extern "C" void InitBattleAction_ov000_02160030(void* action);
extern "C" void InitActionTarget_ov000_02157cdc(void* target);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);

extern "C" Struct_ov000_0215767c* FindActionData_02079e2c(char* actionTables, int actionId);
struct ActionActor_ov000_0215767c_6;
struct BattleAction_ov000_0215767c_7;
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*, ActionActor_ov000_0215767c_6*);
struct ActionTarget_ov000_0215767c_4;
struct BattleAction_ov000_0215767c_5;
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern "C" ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" int IsActionResultFlagSet_ov000_02159f18(void* battle, unsigned long long flags, int flagIndex);
extern "C" void SetActionResult_ov000_0215ccbc(int, ActionResult_ov000_021584e8*, GameObject*, short, short, short, unsigned long long, unsigned char);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);

static inline GameObject* inline_ov000_02153aa4(int arg0) {
    GameState* var0 = GameState::GetInstance();
    return var0->GetCombatantByIndex(arg0);
}

// USA: AddRoundEndHPOrMPAction_ov000_0215c758
extern "C" ARM void AddRoundEndHPOrMPAction_ov000_0215c758(Struct_ov000_0215767c_2* battle, short* combatantIndices, int combatantCount, int changeKind, short* newValues,
                                        short* amounts, unsigned long long* resultFlags) {
    Struct_ov000_0215767c_10* action = GetNextBattleAction_ov000_0215e9d8(battle);
    Struct_ov000_0215767c_8* actor = GetNextActionActor_ov000_0215e918(battle);
    if (action == 0 || actor == 0) {
        return;
    }
    InitBattleAction_ov000_02160030(action);
    memset(actor, 0, 0x30);
    actor->drainedCombatantIndex_1c_ = -1;
    actor->pNext_30_ = 0;
    action->unknown_0_ = 0x3a6;
    if (changeKind == 0) {
        if (combatantCount == 1) {
            action->unknown_0_ = 0x3a2;
        } else {
            action->unknown_0_ = 0x3a3;
        }
    } else if (changeKind == 1) {
        if (combatantCount == 1) {
            action->unknown_0_ = 0x3a4;
        } else {
            action->unknown_0_ = 0x3a5;
        }
    }
    Struct_ov000_0215767c* actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), (short)action->unknown_0_);
    if (actionData != 0) {
        action->messageId_18_ = actionData->firstMessageId_20_0_;
    }
    GameObject* firstCombatant = inline_ov000_02153aa4(combatantIndices[0]);
    actor->unknown_20_ = combatantIndices[0];
    if (firstCombatant != 0) {
        actor->unknown_22_ = firstCombatant->currentStats_->primaryStats.currHP;
        actor->currMP_24_ = firstCombatant->currentStats_->primaryStats.currMP;
    }
    AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)action, (ActionActor_ov000_0215767c_6*)actor);

    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215767c_9* target = GetNextActionTarget_ov000_0215e938(battle);
        if (target == 0) {
            continue;
        }
        InitActionTarget_ov000_02157cdc(target);
        GameObject* combatant = inline_ov000_02153aa4(combatantIndices[i]);
        short amount = amounts[i];
        unsigned char changeKindByte = changeKind;
        short currHP = combatant->currentStats_->primaryStats.currHP;
        short currMP = combatant->currentStats_->primaryStats.currMP;
        if (changeKindByte == 0 || changeKindByte == 1) {
            amount *= -1;
        }
        if (changeKind == 0 || changeKind == 2) {
            currHP = newValues[i];
        } else {
            currMP = newValues[i];
        }
        ActionResult_ov000_021584e8* result = GetNextActionResult_ov000_0215e958(battle);
        if (result == 0) {
            continue;
        }
        SetActionResult_ov000_0215ccbc((int)battle, result, combatant, amount, currHP, currMP, resultFlags[i], 0);
        target->unknown_e_ = combatantIndices[i];
        target->indexCount_17_ = 1;
        AppendTargetResult_ov000_0215ffc4(target, result, 0);
        battle->resultCount_8e02_++;
        if (changeKind == 2) {
            action->messageId_18_ = 0;
            AddActionResultMessage_ov000_0215a88c(battle, result, (unsigned short)actionData->firstMessageId_20_0_);
            AddActionResultMessage_ov000_0215a88c(battle, result, (unsigned short)actionData->thirdMessageId_22_4_);
            if (IsActionResultFlagSet_ov000_02159f18(battle, result->unknown_0_, 2)) {
                AddActionResultMessage_ov000_0215a88c(battle, result, (unsigned short)actionData->deathMessageId_28_0_);
            }
        }
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)action, (ActionTarget_ov000_0215767c_4*)target);
        battle->unknown_8e01_++;
        battle->resultCount_8e02_++;
    }
    battle->unknown_8e24_++;
    battle->unknown_8e00_++;
}
