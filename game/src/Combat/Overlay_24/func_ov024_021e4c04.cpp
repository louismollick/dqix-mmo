#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov024_021e4c04_336 = 0x144 };
#else
enum { Enum_ov024_021e4c04_336 = 0x150 };
#endif

#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
#include "Util/Random.h"

struct Struct_ov024_021e4c04_3 {
    unsigned char unknown_0_[0x8e02];
    unsigned char resultCount_8e02_;
};
struct Struct_ov024_021e4c04_4 {
    int pActionResults_0_;
    int pExtraResults_4_;
    char unknown_8_[0x18 - 0x8];
    unsigned char actionResultCount_18_;
    unsigned char extraResultCount_19_;
    char unknown_1a_[0x1c - 0x1a];
    unsigned char unknown_1c_0_ : 7;
    unsigned char isCriticalHit_1c_7_ : 1;
};
struct Struct_ov024_021e4c04_5 {
    char unknown_0_[0xc];
    Struct_ov024_021e4c04_4* pTarget_c_;
    Struct_ov024_021e4c04_3* pBattle_10_;
};
struct Struct_ov024_021e4c04_6 {
    char unknown_0_[0x10];
    unsigned int flags_10_;
};
struct Struct_ov024_021e4c04_7 {
    unsigned short unknown_0_;
    char unknown_2_[0x22 - 0x2];
    unsigned short unknown_22_0_ : 2;
    unsigned short inactiveCause_22_2_ : 4;
    unsigned short dazzleType_22_6_ : 3;
    unsigned short unknown_23_1_ : 7;
    unsigned char tensionStage_24_;
    char unknown_25_[0x46 - 0x25];
    unsigned char dazzleSusceptibility_46_;
    unsigned char sleepSusceptibility_47_;
    unsigned char deathSusceptibility_48_;
    unsigned char unknown_49_;
    unsigned char confusionSusceptibility_4a_;
    unsigned char spellcastingBlockSusceptibility_4b_;
    unsigned char terrorSusceptibility_4c_;
    unsigned char envenomSusceptibility_4d_;
    unsigned char paralysisSusceptibility_4e_;
    unsigned char attackDownSusceptibility_4f_;
    unsigned char defenseDownSusceptibility_50_;
};
struct Struct_ov024_021e4c04 {
    char unknown_0_[Enum_ov024_021e4c04_336];
    unsigned char* pPartyMemberData_150_;
};
union Struct_ov024_021e4c04_2 { struct { int lowBits_0_; int highBits_4_; }; unsigned long long bits_0_; };

struct Struct_ov024_021da670_6;
struct Struct_ov024_021dd028_5;
struct Struct_ov024_021e4604;
struct Struct_ov024_021dced0_2;
struct ModifiableCombatStats_02088418;
struct Struct_02087860;
struct Struct_ov024_021dbd84_6;
struct Struct_ov024_021dd828;
struct Struct_ov024_021dbaf4_4;
struct Struct_ov024_021ddc80_4;

extern "C" int func_020851ac(unsigned char*);
extern "C" int func_02085644(unsigned char*);
extern "C" int func_02085670(unsigned char*);
extern "C" int IsInstantDeathWeaponEquipped_0208569c(unsigned char*);
extern "C" int IsConfusionWeaponEquipped_020856c8(unsigned char*);
extern "C" int func_020856f4(unsigned char*);
extern "C" int func_02085720(unsigned char*);
extern "C" int func_02085768(unsigned char*);
extern "C" int IsParalysisWeaponEquipped_02085794(unsigned char*);
extern "C" int IsAttackLoweringWeaponEquipped_020857c0(unsigned char*);
extern "C" int func_020857ec(unsigned char*);
extern "C" short HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);
extern "C" int func_ov024_021e47dc(Struct_ov024_021e4604*);
extern "C" int IsSpellcastingBlocked_ov024_021dd010(Struct_ov024_021dced0_2*);
extern "C" void LowerTensionStage_02087704(void*);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
extern "C" int func_02088840(unsigned char*);
extern "C" int CanBePutToSleep_0208830c(unsigned char*);
extern "C" int CanBeConfused_020883ac(unsigned char*);
extern "C" int CanBeEnvenomated_02088540(unsigned char*);
extern "C" int CanBeParalysed_0208824c(unsigned char*);
extern "C" void SetDazzle_02088854(unsigned char*);
extern "C" void SetSleep_02088338(unsigned char*);
extern "C" void ClearAlmaMater_02088b34(unsigned char*);
extern "C" void SetConfusion_020883cc(unsigned char*);
extern "C" void func_020888a4(unsigned char*);
extern "C" int CanBecomeInactive_02088418(ModifiableCombatStats_02088418*, int, int);
extern "C" void SetInactive_02088474(void*, int, int);
extern "C" void SetEnvenomated_02088560(unsigned char*);
extern "C" void SetParalysis_0208826c(unsigned char*);
extern "C" int CanChangeAttackBuff_0208776c(void*, int);
extern "C" int CanChangeDefenseBuff_02087860(Struct_02087860*, unsigned char);
void UpdateCombatantAttack(int, int);
void UpdateCombatantDefense(int, int);
extern "C" int SelectSleepMessage_ov024_021e929c(Struct_ov024_021dbd84_6*, int, int);
extern "C" int SelectConfusionMessage_ov024_021e9320(Struct_ov024_021dd828*, int, int);
extern "C" int func_ov024_021e939c(Struct_ov024_021dbaf4_4*, int, int, int);
extern "C" int SelectParalysisMessage_ov024_021e9464(Struct_ov024_021ddc80_4*, int, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*, void*, int);
struct Struct_ov024_021da9e0_4;
extern "C" void func_ov024_021eb4e4(Struct_ov024_021da9e0_4*, int);
extern "C" void* GetNextActionResult_ov000_0215e958(void*);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, void*, int);
extern "C" int HasEnemyTrait_ov000_02156068(void*, int, int, int);
extern "C" void ApplyDamage_ov000_0215a004(void*, int, int, int, void*, Struct_ov024_021e4c04_6*, int, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, unsigned long long, int);
extern "C" int func_ov024_021e9198(Struct_ov024_021e4c04_5*, int, int, int);
extern "C" int ChangeAttackBuff_020877c0(void*, int);
extern "C" int ChangeDefenseBuff_020878b4(void*, int);
extern "C" int func_ov024_021e94c4(Struct_ov024_021e4c04_5*, int, Struct_ov024_021e4c04_6*, int, signed char, unsigned char, unsigned char);
extern "C" int func_ov024_021e95d4(Struct_ov024_021e4c04_5*, int, Struct_ov024_021e4c04_6*, int, signed char, unsigned char, unsigned char);

static inline int inline_ov000_02169850(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

static inline Struct_ov024_021e4c04_7* inline_ov000_0215a908_5(GameObject* arg0) {
    return (Struct_ov024_021e4c04_7*)arg0->currentStats_;
}

static inline unsigned short inline_ov000_0215a908_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return inline_ov000_0215a908_5(arg0)->unknown_0_; }

// USA: ApplyWeaponAddedEffects_ov024_021e4c04
extern "C" ARM void ApplyWeaponAddedEffects_ov024_021e4c04(Struct_ov024_021e4c04_5* actionRunner, int attackerIndex, int targetIndex, Struct_ov024_021e4c04_6* action, int amount) {
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!combatant) return;
    void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    if (!result) return;
    short hasTension;
    float chance;
    int tensionStage;
    int isEffectApplied = 0;
    int tensionMessageId = 0;
    Struct_ov024_021e4c04_2 resultFlags;
    resultFlags.lowBits_0_ = 0;
    resultFlags.highBits_4_ = 0;
    hasTension = 0;
    int roll = NextRandomMax((Random*)actionRunner->pBattle_10_, 100);
    if (action->flags_10_ & 0x80000) {
        if (!inline_ov000_02169850(attackerIndex)) return;
        Struct_ov024_021e4c04* member = (Struct_ov024_021e4c04*)GetPartyMemberBaseByIndex_0200ff1c(gameState, attackerIndex);
        if (!member) return;

        if (func_020851ac(member->pPartyMemberData_150_)
            && (HasTension_ov024_021da998((Struct_ov024_021da670_6*)combatant) || HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)combatant))) {
            LowerTensionStage_02087704(combatant->currentStats_);
            tensionStage = inline_ov000_0215a908_5(combatant)->tensionStage_24_;
            switch (tensionStage) {
            case 0: tensionMessageId = 0x17f; break;
            case 1: tensionMessageId = 0x180; break;
            case 2: tensionMessageId = 0x181; break;
            case 3: tensionMessageId = 0x259; break;
            }
            SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x1d);
            if (tensionStage == 3) SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 8);
            AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, tensionMessageId);
            isEffectApplied = 1;
        }

        if (func_02085644(member->pPartyMemberData_150_)
            && func_02088840((unsigned char*)combatant->currentStats_)
            && (int)inline_ov000_0215a908_5(combatant)->dazzleSusceptibility_46_ > 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 20.0f)) {
                int dazzleMessageId = func_ov024_021e9198(actionRunner, targetIndex, 1, 1);
                if (!dazzleMessageId) dazzleMessageId = 0x25;
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, dazzleMessageId);
                isEffectApplied = 1;
                SetDazzle_02088854((unsigned char*)combatant->currentStats_);
                inline_ov000_0215a908_5(combatant)->dazzleType_22_6_ = 1;
            }
        }

        if (func_02085670(member->pPartyMemberData_150_)
            && CanBePutToSleep_0208830c((unsigned char*)combatant->currentStats_)
            && (int)inline_ov000_0215a908_5(combatant)->sleepSusceptibility_47_ > 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 20.5f)) {
                hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)combatant);
                int sleepMessageId = SelectSleepMessage_ov024_021e929c((Struct_ov024_021dbd84_6*)actionRunner, targetIndex, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, sleepMessageId);
                isEffectApplied = 1;
                SetSleep_02088338((unsigned char*)combatant->currentStats_);
            }
        }

        if (IsInstantDeathWeaponEquipped_0208569c(member->pPartyMemberData_150_)) {
            chance = 10.5f;
            if (HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 0, 1) == 0 && inline_ov000_0215a908_5(combatant)->deathSusceptibility_48_ == 0) chance = 0.0f;
            if ((float)roll < chance) {
                GameObject* combatant = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
                if (func_ov024_021e47dc((Struct_ov024_021e4604*)combatant)) {
                    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x29);
                    ClearAlmaMater_02088b34((unsigned char*)combatant->currentStats_);
                    ApplyDamage_ov000_0215a004(actionRunner->pBattle_10_, attackerIndex, targetIndex, inline_ov000_0215a908_2(combatant) - 1, &resultFlags, action, actionRunner->pTarget_c_->isCriticalHit_1c_7_ != 0, 0);
                    AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 200);
                } else {
                    ApplyDamage_ov000_0215a004(actionRunner->pBattle_10_, attackerIndex, targetIndex, 0xffff, &resultFlags, action, actionRunner->pTarget_c_->isCriticalHit_1c_7_ != 0, 8);
                    resultFlags.lowBits_0_ = 0;
                    resultFlags.highBits_4_ = 0;
                    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0xd);
                    AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x257);
                }
                actionRunner->pTarget_c_->pActionResults_0_ = 0;
                actionRunner->pTarget_c_->actionResultCount_18_ = 0;
                actionRunner->pTarget_c_->pExtraResults_4_ = 0;
                actionRunner->pTarget_c_->extraResultCount_19_ = 0;
                isEffectApplied = 1;
            }
        }

        if (IsConfusionWeaponEquipped_020856c8(member->pPartyMemberData_150_)
            && CanBeConfused_020883ac((unsigned char*)combatant->currentStats_)
            && inline_ov000_0215a908_5(combatant)->confusionSusceptibility_4a_ != 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 10.5f)) {
                int confusionMessageId = SelectConfusionMessage_ov024_021e9320((Struct_ov024_021dd828*)actionRunner, targetIndex, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, confusionMessageId);
                isEffectApplied = 1;
                SetConfusion_020883cc((unsigned char*)combatant->currentStats_);
            }
        }

        if (func_020856f4(member->pPartyMemberData_150_)
            && IsSpellcastingBlocked_ov024_021dd010((Struct_ov024_021dced0_2*)combatant)
            && inline_ov000_0215a908_5(combatant)->spellcastingBlockSusceptibility_4b_ != 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 25.0f)) {
                int spellcastingBlockMessageId = 0x18;
                if (IsSpellcastingBlocked_ov024_021dd010((Struct_ov024_021dced0_2*)combatant)) spellcastingBlockMessageId = 0x1a;
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, spellcastingBlockMessageId);
                isEffectApplied = 1;
                func_020888a4((unsigned char*)combatant->currentStats_);
            }
        }

        if (func_02085720(member->pPartyMemberData_150_)
            && CanBecomeInactive_02088418((ModifiableCombatStats_02088418*)combatant->currentStats_, 5, 0)
            && inline_ov000_0215a908_5(combatant)->terrorSusceptibility_4c_ != 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 12.5f)) {
                hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)combatant);
                int terrorMessageId = 0x5e;
                if (inline_ov000_0215a908_5(combatant)->inactiveCause_22_2_ == 5) terrorMessageId = 0x60;
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, terrorMessageId);
                isEffectApplied = 1;
                SetInactive_02088474(combatant->currentStats_, 5, 0);
            }
        }

        if (func_02085768(member->pPartyMemberData_150_)
            && CanBeEnvenomated_02088540((unsigned char*)combatant->currentStats_)
            && inline_ov000_0215a908_5(combatant)->envenomSusceptibility_4d_ != 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 12.5f)) {
                int envenomMessageId = func_ov024_021e939c((Struct_ov024_021dbaf4_4*)actionRunner, targetIndex, 1, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, envenomMessageId);
                isEffectApplied = 1;
                SetEnvenomated_02088560((unsigned char*)combatant->currentStats_);
            }
        }

        if (IsParalysisWeaponEquipped_02085794(member->pPartyMemberData_150_)
            && CanBeParalysed_0208824c((unsigned char*)combatant->currentStats_)
            && inline_ov000_0215a908_5(combatant)->paralysisSusceptibility_4e_ != 0) {
            if ((float)roll < (actionRunner->pTarget_c_->isCriticalHit_1c_7_ ? 100.0f : 10.0f)) {
                hasTension = HasTension_ov024_021da998((Struct_ov024_021da670_6*)combatant);
                int paralysisMessageId = SelectParalysisMessage_ov024_021e9464((Struct_ov024_021ddc80_4*)actionRunner, targetIndex, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, paralysisMessageId);
                isEffectApplied = 1;
                SetParalysis_0208826c((unsigned char*)combatant->currentStats_);
            }
        }

        if (IsAttackLoweringWeaponEquipped_020857c0(member->pPartyMemberData_150_)
            && CanChangeAttackBuff_0208776c(combatant->currentStats_, 1)
            && inline_ov000_0215a908_5(combatant)->attackDownSusceptibility_4f_ != 0) {
            chance = 20.0f;
            if ((float)roll < chance) {
                int attackBuff = ChangeAttackBuff_020877c0(combatant->currentStats_, -1);
                UpdateCombatantAttack((int)actionRunner->pBattle_10_, targetIndex);
                int attackMessageId = func_ov024_021e94c4(actionRunner, targetIndex, action, 1, (signed char)attackBuff, 1, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, attackMessageId);
                isEffectApplied = 1;
            }
        }

        if (func_020857ec(member->pPartyMemberData_150_)
            && CanChangeDefenseBuff_02087860((Struct_02087860*)combatant->currentStats_, 1)
            && inline_ov000_0215a908_5(combatant)->defenseDownSusceptibility_50_ != 0) {
            chance = 20.0f;
            if ((float)roll < chance) {
                int defenseBuff = ChangeDefenseBuff_020878b4(combatant->currentStats_, -1);
                UpdateCombatantDefense((int)actionRunner->pBattle_10_, targetIndex);
                int defenseMessageId = func_ov024_021e95d4(actionRunner, targetIndex, action, 1, (signed char)defenseBuff, 1, 1);
                AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, defenseMessageId);
                isEffectApplied = 1;
            }
        }
    }
    if (isEffectApplied) {
        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, combatant, 0, resultFlags.bits_0_, 0);
        AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, result, 2);
        actionRunner->pBattle_10_->resultCount_8e02_++;
        func_ov024_021eb4e4((Struct_ov024_021da9e0_4*)actionRunner, (int)actionRunner->pTarget_c_);
    }
    if (hasTension) {
        void* tensionResetResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
        if (!tensionResetResult) return;
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, tensionResetResult, 0x25c);
        AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, tensionResetResult, 2);
        actionRunner->pBattle_10_->resultCount_8e02_++;
        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, tensionResetResult, combatant, 0, 0, 0);
    }
}
