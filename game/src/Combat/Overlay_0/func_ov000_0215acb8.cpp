#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject* combatant);

struct Struct_ov000_0215acb8 {
    unsigned short actionId_0_;
    char unknown_2_[0x28 - 0x2];
};

struct Struct_ov000_0215acb8_2 {
    char unknown_0_[0x1c];
    short drainedCombatantIndex_1c_;
    short unknown_1e_;
    unsigned short combatantIndex_20_;
    unsigned short currHP_22_;
    unsigned short currMP_24_;
    char unknown_26_[0x30 - 0x26];
    int pNext_30_;
};

struct Struct_ov000_0215acb8_3 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
    char unknown_10_[0x17 - 0x10];
    unsigned char indexCount_17_;
    char unknown_18_[0x24 - 0x18];
};

struct ActionResult_ov000_021584e8 {
    char unknown_0_[0x20];
    int unknown_20_;
};

struct Struct_ov000_0215acb8_4 {
    char unknown_0_[0x7770];
    struct Struct_ov000_0215acb8 absorptionActions_7770_[0x10];
    struct Struct_ov000_0215acb8_2 absorptionActors_79f0_[0x10];
    struct Struct_ov000_0215acb8_3 absorptionTargets_7d30_[0x10];
    struct ActionResult_ov000_021584e8 absorptionResults_7f70_[0x10];
    char unknown_81b0_[0x8e0f - 0x81b0];
    unsigned char absorptionActionCount_8e0f_;
};

extern "C" void InitBattleAction_ov000_02160030(void* action);
extern "C" void InitActionTarget_ov000_02157cdc(void* target);
extern "C" void SetActionResult_ov000_0215ccbc(int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant,
                            short amount, short currHP, short currMP, unsigned long long flags, unsigned char isCriticalHit);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);

struct BattleAction_ov000_0215767c_7;
struct ActionActor_ov000_0215767c_6;
extern "C" void AppendActionActor_ov000_02160068(struct BattleAction_ov000_0215767c_7* action, struct ActionActor_ov000_0215767c_6* actor);
struct BattleAction_ov000_0215767c_5;
struct ActionTarget_ov000_0215767c_4;
extern "C" void AppendActionTarget_ov000_021600cc(struct BattleAction_ov000_0215767c_5* action, struct ActionTarget_ov000_0215767c_4* target);

// USA: QueueMPAbsorptionAction_ov000_0215acb8
extern "C" ARM void QueueMPAbsorptionAction_ov000_0215acb8(struct Struct_ov000_0215acb8_4* battle, int combatantIndex, short absorbedMP, short currMP) {
    if (battle->absorptionActionCount_8e0f_ >= 0x10) {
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
    struct Struct_ov000_0215acb8* action = &battle->absorptionActions_7770_[battle->absorptionActionCount_8e0f_];
    InitBattleAction_ov000_02160030(action);
    struct Struct_ov000_0215acb8_2* actor = &battle->absorptionActors_79f0_[battle->absorptionActionCount_8e0f_];
    memset(actor, 0, 0x30);
    actor->drainedCombatantIndex_1c_ = -1;
    actor->pNext_30_ = 0;
    struct Struct_ov000_0215acb8_3* target = &battle->absorptionTargets_7d30_[battle->absorptionActionCount_8e0f_];
    InitActionTarget_ov000_02157cdc(target);
    struct ActionResult_ov000_021584e8* result = &battle->absorptionResults_7f70_[battle->absorptionActionCount_8e0f_];
    memset(result, 0, 0x20);
    result->unknown_20_ = 0;
    action->actionId_0_ = 0x3af;
    actor->combatantIndex_20_ = combatantIndex;
    actor->currHP_22_ = combatant->currentStats_->primaryStats.currHP;
    actor->currMP_24_ = combatant->currentStats_->primaryStats.currMP;
    SetActionResult_ov000_0215ccbc((int)battle, result, combatant, -absorbedMP, combatant->currentStats_->primaryStats.currHP, currMP, 0x800000000ULL, 0);
    AddActionResultMessage_ov000_0215a88c(battle, result, 0x243);
    target->combatantIndex_e_ = combatantIndex;
    target->indexCount_17_ = 1;
    AppendTargetResult_ov000_0215ffc4(target, result, 0);
    AppendActionActor_ov000_02160068((struct BattleAction_ov000_0215767c_7*)action, (struct ActionActor_ov000_0215767c_6*)actor);
    AppendActionTarget_ov000_021600cc((struct BattleAction_ov000_0215767c_5*)action, (struct ActionTarget_ov000_0215767c_4*)target);
    battle->absorptionActionCount_8e0f_++;
}
