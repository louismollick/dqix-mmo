#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Overlay_0/GetCombatantByID.h>
#include <Util/Random.h>

struct ActionRunner_ov024_021e2bd0;
struct Struct_ov024_021dd028_5;
struct Struct_ov024_021da670_6;
struct Struct_ov024_021e2bd0_2;
struct ModifiableCombatStats_02088418;
struct Struct_ov004_02159fcc { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e2bd0_3 { char unknown_0_[0xc]; Struct_ov004_02159fcc* pTarget_c_; Random* pBattle_10_; };
struct Struct_ov024_021e2bd0_4 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x34];
    unsigned char terrorSusceptibility_4c_;
};
struct Struct_ov024_021e2bd0_5 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    char unknown_8_[0xc];
    unsigned int enemyHitChance_14_0_ : 7;
    unsigned int minHitChance_14_7_ : 7;
    unsigned int unknown_15_6_ : 18;
    unsigned int unknown_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
    char unknown_1c_[0x16];
    short inactiveCause_32_;
};
union Struct_ov024_021e2bd0_6 { struct { int unknown1_0_; int highBits_4_; }; unsigned long long unknown_0_; };

extern "C" int func_ov024_021e8fa4(struct Struct_ov024_021e2bd0_2*, int, int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, Struct_ov024_021e2bd0_6*, int);
extern "C" int CanBecomeInactive_02088418(ModifiableCombatStats_02088418*, int, int);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int, int, int);
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" void SetInactive_02088474(void*, int, int);
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(ActionRunner_ov024_021e2bd0*, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, int, int, int);
extern "C" void AddTensionLostResult_ov024_021e8cfc(Struct_ov024_021e2bd0_3*, GameObject*, int, int);

// USA: ApplyInactiveStatus_ov024_021e2bd0
extern "C" ARM unsigned long long ApplyInactiveStatus_ov024_021e2bd0(Struct_ov024_021e2bd0_3* actionRunner, int attackerIndex, int targetIndex, Struct_ov024_021e2bd0_5* action, int amount) {
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    if (action->effectType_18_5_ != 10) {
        if (amount <= 0) return 0;
        if (((Struct_ov024_021e2bd0_4*)target->currentStats_)->terrorSusceptibility_4c_ == 0) return 0;
        int roll = NextRandomMax(actionRunner->pBattle_10_, 100);
        float chance = 100.0f;
        if (!actionRunner->pTarget_c_->isCriticalHit_1c_7_) {
            int isPartyAttacker;
            if (attackerIndex >= 0 && attackerIndex <= 3) isPartyAttacker = 1; else isPartyAttacker = 0;
            if (isPartyAttacker) chance = (float)action->minHitChance_14_7_;
            else chance = (float)action->enemyHitChance_14_0_;
            if (action->id_4_0_ != 0x239 && action->id_4_0_ != 0x1fc)
                chance *= (float)((Struct_ov024_021e2bd0_4*)target->currentStats_)->terrorSusceptibility_4c_ / 100.0f;
        }
        if ((float)roll >= chance) return 0;
    }
    int statusFlagIndex = func_ov024_021e8fa4((Struct_ov024_021e2bd0_2*)actionRunner, targetIndex, action->inactiveCause_32_);
    if (!statusFlagIndex) return 0;
    Struct_ov024_021e2bd0_6 resultFlags;
    resultFlags.unknown1_0_ = 0;
    resultFlags.highBits_4_ = 0;
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, (unsigned char)statusFlagIndex);
    if (!CanBecomeInactive_02088418((ModifiableCombatStats_02088418*)target->currentStats_, (unsigned char)action->inactiveCause_32_, (unsigned short)action->id_4_0_)) return 0;
    if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, ((Struct_ov024_021e2bd0_4*)target->currentStats_)->statusFlags_14_, 0x80000)) {
        if (statusFlagIndex == 0x12 || statusFlagIndex == 0x15 || statusFlagIndex == 0x1b || statusFlagIndex == 0x1c)
            SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
    }
    int hasSuperHighTension = HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)target);
    int hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)target);
    SetInactive_02088474(target->currentStats_, (unsigned char)action->inactiveCause_32_, (unsigned short)action->id_4_0_);
    if (action->effectType_18_5_ != 10) {
        int messageId = 0;
        switch (action->inactiveCause_32_) {
        case 2: messageId = 0x150; break;
        case 5: messageId = 0x5e; break;
        }
        void* extraResult = AddExtraTargetResult_ov024_021e8ca0((ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
        if (extraResult) SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
    }
    if (hasTension) {
        AddTensionLostResult_ov024_021e8cfc(actionRunner, target, 0, 0);
    } else if (hasSuperHighTension) {
        if (!HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)target))
            AddTensionLostResult_ov024_021e8cfc(actionRunner, target, 8, 0);
    }
    return resultFlags.unknown_0_;
}
