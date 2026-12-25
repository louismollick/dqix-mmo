#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8;
struct Struct_ov024_021e2950_4 { int lowBits_0_; int highBits_4_; };

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
extern "C" void ClearParalysis_020882dc(void* stats);
struct Struct_020885b4;
extern "C" int IsPoisoned_020885b4(struct Struct_020885b4* stats);
struct Struct_02088514;
extern "C" int IsEnvenomated_02088514(struct Struct_02088514* stats);
struct Struct_02088644;
extern "C" void ClearPoison_02088644(struct Struct_02088644* stats);
extern "C" short HealCombatant_ov000_0215a16c(void* battle, int combatantIndex, int amount, short* healedAmount);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, struct Struct_ov024_021e2950_4* flags, int flagIndex);
extern "C" void SetActionResult_ov000_0215ccbc(
    int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant, short amount, short currHP, short currMP,
    struct Struct_ov024_021e2950_4 flags, unsigned char isCriticalHit);

struct Struct_ov024_021e2950 { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e2950_2 {
    char unknown_0_[0xc];
    struct Struct_ov024_021e2950* pTarget_c_;
    void* pBattle_10_;
    int successCount_14_;
};
struct Struct_ov024_021e2950_3 { unsigned char isTurnSkipped_0_0_ : 1; unsigned char unknown_0_1_ : 7; };

static inline unsigned short inline_ov024_021dc700(GameObject* arg0) { return arg0->currentStats_->primaryStats.maxHP; }

extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" void ClearSleep_02088390(void*);
struct Struct_ov024_021de124;
extern "C" int IsConfused_ov024_021de25c(Struct_ov024_021de124*);
extern "C" void ClearConfusion_020883fc(void*);
// USA: ApplyHealAndCureEffect_ov024_021e2950
extern "C" ARM struct ActionResult_ov000_021584e8* ApplyHealAndCureEffect_ov024_021e2950(struct Struct_ov024_021e2950_2* actionRunner, int actorIndex, int targetIndex, int action, int amount) {
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    struct ActionResult_ov000_021584e8* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    if (!result) return 0;
    struct Struct_ov024_021e2950_4 resultFlags;
    resultFlags.lowBits_0_ = 0;
    resultFlags.highBits_4_ = 0;
    short currHP = target->currentStats_->primaryStats.currHP;
    short healedAmount = 0;
    unsigned short maxHP = inline_ov024_021dc700(target);
    if (target->currentStats_->primaryStats.currHP < maxHP) {
        currHP = HealCombatant_ov000_0215a16c(actionRunner->pBattle_10_, targetIndex, amount, &healedAmount);
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x25);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x16);
        actionRunner->successCount_14_++;
    }
    if (IsAsleep_020882f8((unsigned char*)target->currentStats_)) {
        ClearSleep_02088390(target->currentStats_);
        ((struct Struct_ov024_021e2950_3*)((char*)target->currentStats_ + 0x3b))->isTurnSkipped_0_0_ = 1;
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x10);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x40);
        actionRunner->successCount_14_++;
    }
    if (IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)target)) {
        ClearParalysis_020882dc(target->currentStats_);
        ((struct Struct_ov024_021e2950_3*)((char*)target->currentStats_ + 0x3b))->isTurnSkipped_0_0_ = 1;
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x1a);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x1f9);
        actionRunner->successCount_14_++;
    }
    if (IsConfused_ov024_021de25c((Struct_ov024_021de124*)target)) {
        ClearConfusion_020883fc(target->currentStats_);
        ((struct Struct_ov024_021e2950_3*)((char*)target->currentStats_ + 0x3b))->isTurnSkipped_0_0_ = 1;
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x19);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x16f);
        actionRunner->successCount_14_++;
    }
    if (IsPoisoned_020885b4((struct Struct_020885b4*)target->currentStats_) || IsEnvenomated_02088514((struct Struct_02088514*)target->currentStats_)) {
        ClearPoison_02088644((struct Struct_02088644*)target->currentStats_);
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x11);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x54);
        actionRunner->successCount_14_++;
    }
    unsigned short currMP = target->currentStats_->primaryStats.currMP;
    unsigned char isCriticalHit;
    if (actionRunner->pTarget_c_->isCriticalHit_1c_7_) isCriticalHit = 1; else isCriticalHit = 0;
    SetActionResult_ov000_0215ccbc((int)actionRunner->pBattle_10_, result, target, -healedAmount,
        currHP, currMP, resultFlags, isCriticalHit);
    return result;
}
