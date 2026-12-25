#include <globaldefs.h>
#include "Util/Random.h"
#include "GameState/GameState.h"
#include "Combat/Main/CombatCalculations.h"

struct Struct_ov002_021538e4 {
    unsigned int : 8;
    unsigned int spread_1_0_ : 10;
    unsigned int : 14;
    unsigned int : 10;
    unsigned int minAmount_5_2_ : 10;
    unsigned int maxAmount_6_4_ : 10;
    unsigned int : 2;
};

struct Struct_ov002_021538e4_2 {
    int unknown_0_;
    unsigned int : 12;
    unsigned int minScalingStat_5_4_ : 10;
    unsigned int maxScalingStat_6_6_ : 10;
    char unknown_8_[0x10 - 0x8];
    unsigned int flags_10_;
    char unknown_14_[0x18 - 0x14];
    unsigned int : 16;
    unsigned int statScalingKind_1a_0_ : 2;
    unsigned int : 14;
};

// USA: RollFieldRestoreAmount_ov002_021538e4
extern "C" ARM int RollFieldRestoreAmount_ov002_021538e4(void* actionContext, struct Struct_ov002_021538e4_2* actionData, struct Struct_ov002_021538e4* damageData, int casterIndex) {
    struct Random* random = GetBTRandom();
    float restoreAmount = 0.0f;

    if (damageData != 0) {
    if (actionData->statScalingKind_1a_0_ == 2) {
        GameState* gameState = GameState::GetInstance();
        GameObject* caster = GetPartyMemberBaseByIndex_0200ff1c(gameState, casterIndex);
        if (caster == 0) {
            return 0;
        }
        if ((actionData->flags_10_ & 0x8000) != 0) {
            unsigned short magicalMending = caster->baseStats_->primaryStats.magicalMending;
            unsigned int minScalingStat = actionData->minScalingStat_5_4_;
            if (magicalMending <= minScalingStat) {
                unsigned int lowSpread = damageData->spread_1_0_;
                float lowOffset = NextRandomFloatBetween(random, (float)lowSpread * -1.0f, (float)lowSpread);
                unsigned int lowAmount = damageData->minAmount_5_2_;
                restoreAmount = (float)lowAmount + lowOffset;
            } else {
                unsigned int maxScalingStat = actionData->maxScalingStat_6_6_;
                if (magicalMending >= maxScalingStat) {
                    unsigned int highSpread = damageData->spread_1_0_;
                    float highOffset = NextRandomFloatBetween(random, (float)highSpread * -1.0f, (float)highSpread);
                    unsigned int highAmount = damageData->maxAmount_6_4_;
                    restoreAmount = (float)highAmount + highOffset;
                } else {
                    unsigned int rangeEndAmount = damageData->maxAmount_6_4_;
                    unsigned int rangeStartAmount = damageData->minAmount_5_2_;
                    float amountPerStatPoint = (float)(rangeEndAmount - rangeStartAmount) / (float)(actionData->maxScalingStat_6_6_ - minScalingStat);
                    unsigned int scaledAmount = (unsigned int)(int)(amountPerStatPoint * (float)(magicalMending - minScalingStat)) + rangeStartAmount;
                    float scaledAmountFloat = (float)scaledAmount;
                    unsigned int scaledSpread = damageData->spread_1_0_;
                    restoreAmount = scaledAmountFloat + NextRandomFloatBetween(random, (float)scaledSpread * -1.0f, (float)scaledSpread);
                }
            }
        } else {
            unsigned int unscaledMinAmount = damageData->minAmount_5_2_;
            unsigned int unscaledMaxAmount = damageData->maxAmount_6_4_;
            float unscaledRoll = NextRandomFloatBetween(random, (float)unscaledMinAmount, (float)unscaledMaxAmount);
            unsigned int unscaledSpread = damageData->spread_1_0_;
            float unscaledOffset = NextRandomFloatBetween(random, (float)unscaledSpread * -1.0f, (float)unscaledSpread);
            restoreAmount = unscaledRoll + unscaledOffset;
        }
    } else {
        unsigned int minAmount = damageData->minAmount_5_2_;
        unsigned int maxAmount = damageData->maxAmount_6_4_;
        float amountRoll = NextRandomFloatBetween(random, (float)minAmount, (float)maxAmount);
        unsigned int spread = damageData->spread_1_0_;
        float spreadOffset = NextRandomFloatBetween(random, (float)spread * -1.0f, (float)spread);
        restoreAmount = amountRoll + spreadOffset;
    }
    }

    return RoundUp(restoreAmount);
}
