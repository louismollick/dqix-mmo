#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov000_0215c2d0 {
    char unknown_0_[0x20];
    int pNext_20_;
};

struct Struct_ov000_0215767c_8 {
    char unknown_0_[4];
    int unknown_4_;
    char unknown_8_[0x1c - 8];
    short drainedCombatantIndex_1c_;
    short unknown_1e_;
    unsigned short unknown_20_;
    char unknown_22_[0x27 - 0x22];
    unsigned char messageResultCount_27_;
    char unknown_28_[0x30 - 0x28];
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
    char unknown_2_[6];
    unsigned char actorCount_8_;
    unsigned char targetCount_9_;
    char unknown_a_;
    unsigned char flags_b_;
};

struct Struct_ov000_0215767c_2 {
    char unknown_0_[0x8e00];
    unsigned char unknown_8e00_;
    unsigned char unknown_8e01_;
    unsigned char resultCount_8e02_;
    char unknown_8e03_[0x8e24 - 0x8e03];
    int unknown_8e24_;
};

struct BattleAction_ov000_0215440c_2;
extern "C" Struct_ov000_0215767c_8* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" Struct_ov000_0215767c_10* GetNextBattleAction_ov000_0215e9d8(void* battle);
extern "C" Struct_ov000_0215767c_8* GetNextActionActor_ov000_0215e918(void* battle);
extern "C" Struct_ov000_0215767c_9* GetNextActionTarget_ov000_0215e938(void* battle);
extern "C" void InitBattleAction_ov000_02160030(void* action);
extern "C" void InitActionTarget_ov000_02157cdc(void* target);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
struct ActionActor_ov000_0215767c_6;
struct BattleAction_ov000_0215767c_7;
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*, ActionActor_ov000_0215767c_6*);
struct ActionTarget_ov000_0215767c_4;
struct BattleAction_ov000_0215767c_5;
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern "C" Struct_ov000_0215c2d0* GetNextActionResult_ov000_0215e958(void* battle);
struct ActionResult_ov000_021584e8;
extern "C" void SetActionResult_ov000_0215ccbc(int, ActionResult_ov000_021584e8*, GameObject*, short, short, short, unsigned long long, unsigned char);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);

static inline GameObject* inline_ov000_02153aa4(int arg0) {
    GameState* var0 = GameState::GetInstance();
    return var0->GetCombatantByIndex(arg0);
}

static inline short inline_ov000_021584e8(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }
static inline short inline_ov000_021584e8_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currMP; }

// USA: MoveActorMessagesToNewAction_ov000_0215c2d0
extern "C" ARM void MoveActorMessagesToNewAction_ov000_0215c2d0(Struct_ov000_0215767c_2* battle, Struct_ov000_0215767c_10* action) {
    for (int i = 0; i < action->actorCount_8_; i++) {
        Struct_ov000_0215767c_8* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, i);
        if (actor == 0) {
            continue;
        }
        GameObject* combatant = inline_ov000_02153aa4((short)actor->unknown_20_);
        if (combatant == 0) {
            continue;
        }
        int messageResultCount = actor->messageResultCount_27_;
        if (messageResultCount <= 0) {
            continue;
        }
        Struct_ov000_0215767c_10* newAction = GetNextBattleAction_ov000_0215e9d8(battle);
        if (newAction == 0) {
            continue;
        }
        InitBattleAction_ov000_02160030(newAction);
        Struct_ov000_0215767c_8* newActor = GetNextActionActor_ov000_0215e918(battle);
        if (newActor == 0) {
            continue;
        }
        memset(newActor, 0, 0x30);
        newActor->drainedCombatantIndex_1c_ = -1;
        newActor->pNext_30_ = 0;
        Struct_ov000_0215767c_9* newTarget = GetNextActionTarget_ov000_0215e938(battle);
        if (newTarget == 0) {
            continue;
        }
        InitActionTarget_ov000_02157cdc(newTarget);
        Struct_ov000_0215c2d0* newResult = GetNextActionResult_ov000_0215e958(battle);
        if (newResult == 0) {
            continue;
        }
        memset(newResult, 0, 0x20);
        newResult->pNext_20_ = 0;
        newAction->unknown_0_ = 0x3b0;
        memcpy(newActor, actor, sizeof(Struct_ov000_0215767c_8));
        actor->unknown_4_ = 0;
        actor->messageResultCount_27_ = 0;
        actor->drainedCombatantIndex_1c_ = -1;
        actor->unknown_1e_ = 0;
        SetActionResult_ov000_0215ccbc((int)battle, (ActionResult_ov000_021584e8*)newResult, combatant, 0, inline_ov000_021584e8(combatant), inline_ov000_021584e8_2(combatant), 0, 0);
        newTarget->unknown_e_ = actor->unknown_20_;
        newTarget->indexCount_17_ = 1;
        AppendTargetResult_ov000_0215ffc4(newTarget, newResult, 0);
        newAction->flags_b_ |= 4;
        AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)newAction, (ActionActor_ov000_0215767c_6*)newActor);
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)newAction, (ActionTarget_ov000_0215767c_4*)newTarget);
        battle->unknown_8e24_++;
        battle->unknown_8e00_++;
        battle->unknown_8e01_++;
        battle->resultCount_8e02_++;
    }
}
