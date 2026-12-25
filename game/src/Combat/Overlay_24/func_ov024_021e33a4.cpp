#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Overlay_0/GetCombatantByID.h>
#include <Util/Random.h>

struct Struct_ov024_021dbd84_6;
struct ActionRunner_ov024_021e2bd0;
struct Struct_ov024_021da670_6;
struct Struct_ov004_02159fcc { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e2bd0_3 { char unknown_0_[0xc]; Struct_ov004_02159fcc* pTarget_c_; Random* pBattle_10_; };
struct Struct_ov024_021e2bd0_4 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x2f];
    unsigned char sleepSusceptibility_47_;
};
struct Struct_ov024_021e303c {
    char unknown_0_[0x14];
    unsigned int enemyHitChance_14_0_ : 7;
    unsigned int minHitChance_14_7_ : 7;
    unsigned int unknown_15_6_ : 18;
};
union Struct_ov024_021e2bd0_6 { struct { int unknown_0_; int highBits_4_; }; unsigned long long unknown1_0_; };

extern "C" int CanBePutToSleep_0208830c(unsigned char*);
extern "C" int SelectSleepMessage_ov024_021e929c(Struct_ov024_021dbd84_6*, int, int);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int, int, int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, Struct_ov024_021e2bd0_6*, int);
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" void SetSleep_02088338(unsigned char*);
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(ActionRunner_ov024_021e2bd0*, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, int, int, int);
extern "C" void AddTensionLostResult_ov024_021e8cfc(Struct_ov024_021e2bd0_3*, GameObject*, int, int);

// USA: ApplySleepStatus_ov024_021e33a4
extern "C" ARM unsigned long long ApplySleepStatus_ov024_021e33a4(Struct_ov024_021e2bd0_3* actionRunner, int attackerIndex, int targetIndex, Struct_ov024_021e303c* action, int amount) {
    if (amount <= 0) return 0;
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    if (((Struct_ov024_021e2bd0_4*)target->currentStats_)->sleepSusceptibility_47_ == 0) return 0;
    if (!CanBePutToSleep_0208830c((unsigned char*)target->currentStats_)) return 0;
    int roll = NextRandomMax(actionRunner->pBattle_10_, 100);
    float chance = 100.0f;
    if (!actionRunner->pTarget_c_->isCriticalHit_1c_7_) {
        int isPartyAttacker;
        if (attackerIndex >= 0 && attackerIndex <= 3) isPartyAttacker = 1; else isPartyAttacker = 0;
        if (isPartyAttacker) chance = (float)action->minHitChance_14_7_;
        else chance = (float)action->enemyHitChance_14_0_;
        chance *= (float)((Struct_ov024_021e2bd0_4*)target->currentStats_)->sleepSusceptibility_47_ / 100.0f;
    }
    if ((float)roll >= chance) return 0;
    int messageId = SelectSleepMessage_ov024_021e929c((Struct_ov024_021dbd84_6*)actionRunner, targetIndex, 1);
    Struct_ov024_021e2bd0_6 resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.highBits_4_ = 0;
    if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, ((Struct_ov024_021e2bd0_4*)target->currentStats_)->statusFlags_14_, 0x10))
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
    int hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)target);
    SetSleep_02088338((unsigned char*)target->currentStats_);
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0xe);
    void* extraResult = AddExtraTargetResult_ov024_021e8ca0((ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
    if (extraResult) SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
    if (hasTension) AddTensionLostResult_ov024_021e8cfc(actionRunner, target, 0, 0);
    return resultFlags.unknown1_0_;
}
