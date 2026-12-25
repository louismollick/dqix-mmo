#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
#include "Util/Random.h"

struct Struct_ov024_021dd828;
struct ActionRunner_ov024_021e2bd0;
extern "C" int CanBeConfused_020883ac(unsigned char* stats);
extern "C" int SelectConfusionMessage_ov024_021e9320(struct Struct_ov024_021dd828* actionRunner, int targetIndex, int isApplied);
extern "C" int CanPlayStatusDamageAnimation_ov024_021eb4b0(int actionRunner, int statusFlags, int statusBit);
extern "C" void SetConfusion_020883cc(unsigned char* stats);
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021e386c_3 {
    char unknown_0_[0x14];
    int statusFlags_14_;
    char unknown_18_[0x4a - 0x18];
    unsigned char confusionSusceptibility_4a_;
};
struct Struct_ov024_021e386c_4 {
    unsigned int enemyHitChance_0_0_ : 7;
    unsigned int minHitChance_0_7_ : 7;
    unsigned int unknown_1_6_ : 18;
};
struct Struct_ov024_021e386c_5 {
    char unknown_0_[0x14];
    struct Struct_ov024_021e386c_4 hitChances_14_;
};
struct Struct_ov024_021e386c { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char isCriticalHit_1c_7_ : 1; };
struct Struct_ov024_021e386c_2 {
    char unknown_0_[0xc];
    struct Struct_ov024_021e386c* pTarget_c_;
    void* pBattle_10_;
};

static inline struct Struct_ov024_021e386c_3* inline_ov000_0215a908_5(GameObject* arg0) {
    return (struct Struct_ov024_021e386c_3*)arg0->currentStats_;
}

static inline int inline_ov024_021ddf5c(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: ApplyConfusionStatus_ov024_021e386c
extern "C" ARM unsigned long long ApplyConfusionStatus_ov024_021e386c(struct Struct_ov024_021e386c_2* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021e386c_5* action, int amount) {
    if (amount <= 0) return 0;
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    if (inline_ov000_0215a908_5(target)->confusionSusceptibility_4a_ == 0) return 0;
    if (!CanBeConfused_020883ac((unsigned char*)inline_ov000_0215a908_5(target))) return 0;
    int roll = NextRandomMax((struct Random*)actionRunner->pBattle_10_, 100);
    float chance = 100.0f;
    if (!actionRunner->pTarget_c_->isCriticalHit_1c_7_) {
        if (inline_ov024_021ddf5c(attackerIndex)) chance = action->hitChances_14_.minHitChance_0_7_;
        else chance = action->hitChances_14_.enemyHitChance_0_0_;
        chance = chance * (inline_ov000_0215a908_5(target)->confusionSusceptibility_4a_ / 100.0f);
    }
    if (roll >= chance) return 0;
    int messageId = SelectConfusionMessage_ov024_021e9320((struct Struct_ov024_021dd828*)actionRunner, targetIndex, 1);
    union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.unknown_4_ = 0;
    if (CanPlayStatusDamageAnimation_ov024_021eb4b0((int)actionRunner, inline_ov000_0215a908_5(target)->statusFlags_14_, 0x20)) {
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x2b);
    }
    SetConfusion_020883cc((unsigned char*)inline_ov000_0215a908_5(target));
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x17);
    void* extraResult = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)actionRunner, messageId);
    if (extraResult) {
        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0);
    }
    return resultFlags.unknown1_0_;
}
