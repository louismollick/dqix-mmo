#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_02010088;
struct ActionResult_ov000_021584e8;

struct Struct_ov000_0215af54 {
    unsigned short actionId_0_;
    char unknown_2_[0xb - 0x2];
    unsigned char flags_b_;
    char unknown_c_[0x28 - 0xc];
};

struct Struct_ov000_0215af54_2 {
    char unknown_0_[0x1c];
    short drainedCombatantIndex_1c_;
    char unknown_1e_[0x20 - 0x1e];
    short combatantIndex_20_;
    unsigned short currHP_22_;
    unsigned short currMP_24_;
    char unknown_26_[0x30 - 0x26];
    int pNext_30_;
};

struct Struct_ov000_0215af54_3 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
    char unknown_10_[0x17 - 0x10];
    unsigned char indexCount_17_;
    char unknown_18_[0x24 - 0x18];
};

struct Struct_ov000_0215af54_4 {
    char unknown_0_[0x20];
    int pNext_20_;
};

struct Struct_ov000_0215af54_5 {
    char unknown_0_[0x6d30];
    struct Struct_ov000_0215af54 queuedActions_6d30_[16];
    struct Struct_ov000_0215af54_2 queuedActors_6fb0_[16];
    struct Struct_ov000_0215af54_3 queuedTargets_72f0_[16];
    struct Struct_ov000_0215af54_4 queuedResults_7530_[16];
    char unknown_7770_[0x8e10 - 0x7770];
    unsigned char queuedActionCount_8e10_;
    unsigned char queuedActorCount_8e11_;
    unsigned char queuedTargetCount_8e12_;
    unsigned char queuedResultCount_8e13_;
};

extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject* combatant);
extern "C" void InitBattleAction_ov000_02160030(void* action);
extern "C" void InitActionTarget_ov000_02157cdc(void* target);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResult_ov000_0215ccbc(int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant,
                            short amount, short currHP, short currMP, unsigned long long flags, unsigned char isCriticalHit);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);
struct BattleAction_ov000_0215767c_7;
struct ActionActor_ov000_0215767c_6;
struct BattleAction_ov000_0215767c_5;
struct ActionTarget_ov000_0215767c_4;
extern "C" void AppendActionActor_ov000_02160068(struct BattleAction_ov000_0215767c_7* action, struct ActionActor_ov000_0215767c_6* actor);
extern "C" void AppendActionTarget_ov000_021600cc(struct BattleAction_ov000_0215767c_5* action, struct ActionTarget_ov000_0215767c_4* target);

static inline int inline_ov000_02156cc4_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

static inline short inline_ov000_021584e8(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }
static inline short inline_ov000_021584e8_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currMP; }

// USA: QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54
extern "C" ARM void QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(struct Struct_ov000_0215af54_5* battle, int combatantIndex, int isCoupDeGrace) {
    struct Struct_ov000_0215af54* action;
    struct Struct_ov000_0215af54_2* actor;
    struct Struct_ov000_0215af54_3* target;
    struct Struct_ov000_0215af54_4* result;
    if (battle->queuedActionCount_8e10_ >= 16 || battle->queuedActorCount_8e11_ >= 16 || battle->queuedTargetCount_8e12_ >= 16 || battle->queuedResultCount_8e13_ >= 16) {
        return;
    }
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (combatant == NULL) {
        return;
    }
    if (IsDead_02010088((struct Struct_02010088*)combatant)) {
        return;
    }
    if (HasLeftBattle_ov000_02153c0c(combatant)) {
        return;
    }

    action = &battle->queuedActions_6d30_[battle->queuedActionCount_8e10_];
    InitBattleAction_ov000_02160030(action);
    actor = &battle->queuedActors_6fb0_[battle->queuedActorCount_8e11_];
    memset(actor, 0, 0x30);
    actor->drainedCombatantIndex_1c_ = -1;
    actor->pNext_30_ = 0;
    target = &battle->queuedTargets_72f0_[battle->queuedTargetCount_8e12_];
    InitActionTarget_ov000_02157cdc(target);
    result = &battle->queuedResults_7530_[battle->queuedResultCount_8e13_];
    memset(result, 0, 0x20);
    result->pNext_20_ = 0;

    if (isCoupDeGrace == 0) {
        if (inline_ov000_02156cc4_2(combatantIndex)) {
            action->actionId_0_ = 0x39c;
        } else {
            action->actionId_0_ = 0x39d;
        }
        AddActionResultMessage_ov000_0215a88c(battle, result, 0x35);
    } else {
        action->actionId_0_ = 0x39a;
        AddActionResultMessage_ov000_0215a88c(battle, result, 0x213);
    }
    action->flags_b_ |= 4;

    actor->combatantIndex_20_ = combatantIndex;
    actor->currHP_22_ = combatant->currentStats_->primaryStats.currHP;
    actor->currMP_24_ = combatant->currentStats_->primaryStats.currMP;
    SetActionResult_ov000_0215ccbc((int)battle, (struct ActionResult_ov000_021584e8*)result, combatant, 0, inline_ov000_021584e8(combatant), inline_ov000_021584e8_2(combatant), 0, 0);
    target->combatantIndex_e_ = combatantIndex;
    target->indexCount_17_ = 1;
    AppendTargetResult_ov000_0215ffc4(target, result, 0);
    AppendActionActor_ov000_02160068((struct BattleAction_ov000_0215767c_7*)action, (struct ActionActor_ov000_0215767c_6*)actor);
    AppendActionTarget_ov000_021600cc((struct BattleAction_ov000_0215767c_5*)action, (struct ActionTarget_ov000_0215767c_4*)target);

    battle->queuedActionCount_8e10_++;
    battle->queuedActorCount_8e11_++;
    battle->queuedTargetCount_8e12_++;
    battle->queuedResultCount_8e13_++;
}
