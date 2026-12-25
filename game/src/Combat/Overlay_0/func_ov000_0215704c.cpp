#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

struct ModifiableCombatStats_02088418;

struct Struct_ov000_0215704c {
    char unknown_0_[0x22];
    unsigned short unknown_22_0_ : 12;
    unsigned short enthrallKind_23_4_ : 2;
    char unknown_24_[0x28 - 0x24];
    short enthrallerIndex_28_;
    char unknown_2a_[0x4a - 0x2a];
    unsigned char confusionSusceptibility_4a_;
    char unknown_4b_[0x4e - 0x4b];
    unsigned char paralysisSusceptibility_4e_;
    char unknown_4f_[0x53 - 0x4f];
    unsigned char enthrallSusceptibility_53_;
};

struct Struct_ov000_0215704c_2 {
    char unknown_0_[0x138];
    struct Struct_ov000_0215704c* pCurrentStats_138_;
};

struct Struct_ov000_02182a64 {
    short combatantIndices_0_[4];
};

struct Struct_ov000_0215704c_3 {
    unsigned char weight_0_;
    unsigned char susceptibility_1_;
    unsigned char enthrallKind_2_;
    unsigned char isAllowed_3_;
};

struct Struct_ov000_02182aa0 {
    struct Struct_ov000_0215704c_3 effects_0_[3];
};

extern struct Struct_ov000_02182a64 gInitialPartyCombatantIndices_ov000_02182a64;
extern struct Struct_ov000_02182aa0 gInitialCharmEffectTable_ov000_02182aa0;

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(struct Random* battle, short* indices, int maxCount, int filterFlags);
extern "C" int IsCombatantIncapacitated_ov000_02155f9c(struct Random* battle, int combatantIndex, int isConfusionCounted);
extern "C" float func_ov000_0215641c(struct Random* arg0, int arg1);
int NextRandomMax(struct Random* random, int maximum);
extern "C" int CanBecomeInactive_02088418(struct ModifiableCombatStats_02088418* stats, int cause, int actionId);
extern "C" int CanBeParalysed_0208824c(unsigned char* stats);
extern "C" int CanBeConfused_020883ac(unsigned char* stats);

static inline int inline_ov000_02156cc4_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: TryEnthrallEnemy_ov000_0215704c
extern "C" ARM int TryEnthrallEnemy_ov000_0215704c(struct Random* battle, int combatantIndex) {
    int partyCount;
    GameState* gameState;
    if (inline_ov000_02156cc4_2(combatantIndex)) {
        return 0;
    }
    struct Struct_ov000_02182a64 partyIndices = gInitialPartyCombatantIndices_ov000_02182a64;
    partyCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, partyIndices.combatantIndices_0_, 4, 1);
    struct Struct_ov000_0215704c_2* enemy = (struct Struct_ov000_0215704c_2*)GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (enemy == NULL) {
        return 0;
    }
    if (IsCombatantIncapacitated_ov000_02155f9c(battle, combatantIndex, 0)) {
        return 0;
    }
    if (enemy->pCurrentStats_138_->enthrallSusceptibility_53_ == 0) {
        return 0;
    }
    gameState = GameState::GetInstance();
    for (int i = 0; i < partyCount; i++) {
        if (GetPartyMemberBaseByIndex_0200ff1c(gameState, partyIndices.combatantIndices_0_[i]) == NULL) {
            continue;
        }
        float enthrallChance = func_ov000_0215641c(battle, partyIndices.combatantIndices_0_[i]);
        enthrallChance *= enemy->pCurrentStats_138_->enthrallSusceptibility_53_ / 100.0f;
        if (enthrallChance > NextRandomMax(battle, 100)) {
            struct Struct_ov000_02182aa0 effectTable = gInitialCharmEffectTable_ov000_02182aa0;
            effectTable.effects_0_[0].isAllowed_3_ = CanBecomeInactive_02088418((struct ModifiableCombatStats_02088418*)enemy->pCurrentStats_138_, 10, 0);
            effectTable.effects_0_[1].susceptibility_1_ = enemy->pCurrentStats_138_->paralysisSusceptibility_4e_;
            effectTable.effects_0_[1].isAllowed_3_ = CanBeParalysed_0208824c((unsigned char*)enemy->pCurrentStats_138_);
            effectTable.effects_0_[2].susceptibility_1_ = enemy->pCurrentStats_138_->confusionSusceptibility_4a_;
            effectTable.effects_0_[2].isAllowed_3_ = CanBeConfused_020883ac((unsigned char*)enemy->pCurrentStats_138_);
            int effectRoll = NextRandomMax(battle, 100);
            for (int j = 0; j < 3; j++) {
                if (effectTable.effects_0_[j].weight_0_ > effectRoll) {
                    if (effectTable.effects_0_[j].susceptibility_1_ && effectTable.effects_0_[j].isAllowed_3_) {
                        enemy->pCurrentStats_138_->enthrallKind_23_4_ = effectTable.effects_0_[j].enthrallKind_2_;
                        enemy->pCurrentStats_138_->enthrallerIndex_28_ = partyIndices.combatantIndices_0_[i];
                        return 1;
                    }
                }
                effectRoll -= effectTable.effects_0_[j].weight_0_;
            }
        }
    }
    return 0;
}
