#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Overlay_0/GetCombatantByID.h>
#include <Util/Random.h>

struct Struct_ov024_021ddc80_4;
struct ActionRunner_ov024_021e2bd0;
struct Struct_ov024_021da670_6;
struct Struct_ov004_02159fcc { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e2bd0_3 { char unknown_0_[0xc]; Struct_ov004_02159fcc* pTarget_c_; Random* pBattle_10_; };
struct Struct_ov024_021e2bd0_4 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x36];
    unsigned char paralysisSusceptibility_4e_;
};
struct Struct_ov024_021e303c {
    int unknown_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    char unknown_8_[0xc];
    unsigned int enemyHitChance_14_0_ : 7;
    unsigned int minHitChance_14_7_ : 7;
    unsigned int unknown_15_6_ : 18;
};
union Struct_ov024_021e2bd0_6 { struct { int unknown_0_; int highBits_4_; }; unsigned long long unknown1_0_; };

extern "C" int HasEnemyTrait_ov000_02156068(void*, int, int, int);
extern "C" int CanBeParalysed_0208824c(unsigned char*);
extern "C" int SelectParalysisMessage_ov024_021e9464(Struct_ov024_021ddc80_4*, int, int);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int, int, int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, Struct_ov024_021e2bd0_6*, int);
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" void SetParalysis_0208826c(unsigned char*);
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(ActionRunner_ov024_021e2bd0*, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, int, int, int);
extern "C" void AddTensionLostResult_ov024_021e8cfc(Struct_ov024_021e2bd0_3*, GameObject*, int, int);

// USA: ApplyParalysisStatus_ov024_021e3a34
extern "C" ARM unsigned long long ApplyParalysisStatus_ov024_021e3a34(Struct_ov024_021e2bd0_3* actionRunner, int attackerIndex, int targetIndex, Struct_ov024_021e303c* action, int amount) {
    if (amount <= 0) return 0;
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    if (action->id_4_0_ == 0x52) {
        if (!HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 9, 0)) return 0;
    } else if (action->id_4_0_ == 0x58) {
        if (!HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 0, 1)
            && ((Struct_ov024_021e2bd0_4*)target->currentStats_)->paralysisSusceptibility_4e_ == 0) return 0;
    } else if (((Struct_ov024_021e2bd0_4*)target->currentStats_)->paralysisSusceptibility_4e_ == 0) return 0;
    if (!CanBeParalysed_0208824c((unsigned char*)target->currentStats_)) return 0;
    int roll = NextRandomMax(actionRunner->pBattle_10_, 100);
    float chance = 100.0f;
    if (!actionRunner->pTarget_c_->isCriticalHit_1c_7_) {
        int isPartyAttacker;
        if (attackerIndex >= 0 && attackerIndex <= 3) isPartyAttacker = 1; else isPartyAttacker = 0;
        if (isPartyAttacker) chance = (float)action->minHitChance_14_7_;
        else chance = (float)action->enemyHitChance_14_0_;
        chance *= (float)((Struct_ov024_021e2bd0_4*)target->currentStats_)->paralysisSusceptibility_4e_ / 100.0f;
        switch (action->id_4_0_) {
        case 0x52:
            chance = 25.0f;
            break;
        case 0x58:
            if (HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 0, 1)) chance = 12.5f;
            break;
        }
    }
    if ((float)roll >= chance) return 0;
    int messageId = SelectParalysisMessage_ov024_021e9464((Struct_ov024_021ddc80_4*)actionRunner, targetIndex, 1);
    Struct_ov024_021e2bd0_6 resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.highBits_4_ = 0;
    if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, ((Struct_ov024_021e2bd0_4*)target->currentStats_)->statusFlags_14_, 8))
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
    int hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)target);
    SetParalysis_0208826c((unsigned char*)target->currentStats_);
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x18);
    void* extraResult = AddExtraTargetResult_ov024_021e8ca0((ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
    if (extraResult) SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
    if (hasTension) AddTensionLostResult_ov024_021e8cfc(actionRunner, target, 0, 0);
    return resultFlags.unknown1_0_;
}
