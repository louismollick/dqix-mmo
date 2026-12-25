#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Overlay_0/GetCombatantByID.h>
#include <Util/Random.h>

struct Struct_ov024_021dbaf4_4;
struct ActionRunner_ov024_021e2bd0;
struct Struct_020885e0;
struct Struct_02088624;
struct Struct_ov004_02159fcc { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e2bd0_3 { char unknown_0_[0xc]; Struct_ov004_02159fcc* pTarget_c_; Random* pBattle_10_; };
struct Struct_ov024_021e2bd0_4 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x35];
    unsigned char envenomSusceptibility_4d_;
};
struct Struct_ov024_021e303c {
    char unknown_0_[0x14];
    unsigned int enemyHitChance_14_0_ : 7;
    unsigned int minHitChance_14_7_ : 7;
    unsigned int unknown_15_6_ : 18;
    char unknown_18_[0x1a];
    short isEnvenom_32_;
};
union Struct_ov024_021e2bd0_6 { struct { int unknown_0_; int highBits_4_; }; unsigned long long unknown1_0_; };

extern "C" int CanBeEnvenomated_02088540(unsigned char*);
extern "C" int func_020885e0(Struct_020885e0*);
extern "C" int func_ov024_021e939c(Struct_ov024_021dbaf4_4*, int, int, int);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int, int, int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, Struct_ov024_021e2bd0_6*, int);
extern "C" void SetEnvenomated_02088560(unsigned char*);
extern "C" void SetPoisoned_02088624(Struct_02088624*);
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(ActionRunner_ov024_021e2bd0*, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, int, int, int);

// USA: ApplyPoisonStatus_ov024_021e303c
extern "C" ARM unsigned long long ApplyPoisonStatus_ov024_021e303c(Struct_ov024_021e2bd0_3* actionRunner, int attackerIndex, int targetIndex, Struct_ov024_021e303c* action, int amount) {
    if (amount <= 0) return 0;
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    if (((Struct_ov024_021e2bd0_4*)target->currentStats_)->envenomSusceptibility_4d_ == 0) return 0;
    if (action->isEnvenom_32_ > 0) {
        if (!CanBeEnvenomated_02088540((unsigned char*)target->currentStats_)) return 0;
    } else if (!func_020885e0((Struct_020885e0*)target->currentStats_)) return 0;
    int roll = NextRandomMax(actionRunner->pBattle_10_, 100);
    float chance = 100.0f;
    if (!actionRunner->pTarget_c_->isCriticalHit_1c_7_) {
        int isPartyAttacker;
        if (attackerIndex >= 0 && attackerIndex <= 3) isPartyAttacker = 1; else isPartyAttacker = 0;
        if (isPartyAttacker) chance = (float)action->minHitChance_14_7_;
        else chance = (float)action->enemyHitChance_14_0_;
        chance *= (float)((Struct_ov024_021e2bd0_4*)target->currentStats_)->envenomSusceptibility_4d_ / 100.0f;
    }
    int isEnvenom = 0;
    if (action->isEnvenom_32_ > 0) isEnvenom = 1;
    if ((float)roll >= chance) return 0;
    int messageId = func_ov024_021e939c((Struct_ov024_021dbaf4_4*)actionRunner, targetIndex, isEnvenom, 1);
    Struct_ov024_021e2bd0_6 resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.highBits_4_ = 0;
    if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, ((Struct_ov024_021e2bd0_4*)target->currentStats_)->statusFlags_14_, 2))
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
    if (isEnvenom) SetEnvenomated_02088560((unsigned char*)target->currentStats_);
    else SetPoisoned_02088624((Struct_02088624*)target->currentStats_);
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0xf);
    void* extraResult = AddExtraTargetResult_ov024_021e8ca0((ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
    if (extraResult) SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
    return resultFlags.unknown1_0_;
}
