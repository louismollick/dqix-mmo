#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Main/BattleList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov024_021fdf04 {
    PrimaryCombatStats primaryStats_0_;
    unsigned int statusFlags_14_;
    unsigned char unknown_18_[0x21 - 0x18];
    unsigned char stance_21_;
    unsigned char unknown_22_[0x58 - 0x22];
    signed int attackBuff_58_0_ : 3;
    signed int defenseBuff_58_3_ : 3;
    signed int agilityBuff_58_6_ : 3;
    signed int unknown_59_1_ : 3;
    signed int magicalMightBuff_59_4_ : 3;
    signed int magicalMendingBuff_59_7_ : 3;
    signed int spellResistanceBuff_5a_2_ : 3;
    signed int breathResistanceBuff_5a_5_ : 3;
};
struct Struct_ov024_021fdf04_7 {
    unsigned char unknown_0_[0xa];
    unsigned short unknown_a_0_ : 11;
    unsigned short unknown_b_3_ : 1;
};
struct Struct_ov024_021fdf04_8 {
    unsigned char unknown_0_[4];
    short objectIndex_4_;
    unsigned char unknown_6_[0x138 - 6];
    Struct_ov024_021fdf04* pCurrentStats_138_;
    unsigned char unknown_13c_[0x144 - 0x13c];
#if defined(jpn)
    union {
        Struct_ov024_021fdf04_7* pMonsterData_144_;
        unsigned char* pPartyMemberData_150_;
    };
    unsigned char unknown_148_[0x17c - 0x148];
#else
    Struct_ov024_021fdf04_7* pMonsterData_144_;
    unsigned char unknown1_148_[0x150 - 0x148];
    unsigned char* pPartyMemberData_150_;
    unsigned char unknown_154_[0x17c - 0x154];
#endif
    unsigned char groupIndex_17c_;
    unsigned char inline_ov024_021fdf04() const { return groupIndex_17c_; }
};
struct Struct_ov024_021fdf04_2 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_0_ : 8;
    unsigned int targetSide_9_0_ : 2;
    unsigned int unknown_9_2_ : 22;
    unsigned int unknown_c_;
    unsigned int flags_10_;
    unsigned int unknown_14_0_ : 28;
    unsigned int targetScope_17_4_ : 4;
    unsigned int unknown_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
    unsigned int unknown_1c_0_ : 14;
    unsigned int pickMode_1d_6_ : 5;
    unsigned int unknown_1e_3_ : 13;
    unsigned int unknown_20_[4];
    short amount_30_;
};
struct Struct_ov024_021fdf04_3 {
    unsigned char pickCount_0_0_ : 6;
    unsigned char unknown_0_6_ : 1;
    unsigned char unknown_0_7_ : 1;
};
struct Struct_ov024_021fdf04_4 {
    float amount_0_;
    unsigned char unknown_4_, unknown_5_, unknown_6_, unknown_7_, kind_8_;
    Struct_ov024_021fdf04_3 unknown_9_;
    unsigned char unknown_a_[2];
};
struct ActionEffectList_ov024_021f6a1c {
    Struct_ov024_021fdf04_4 unknown_0_[16];
    int count_c0_;
    float unknown_c4_;
    ActionEffectList_ov024_021f6a1c() { memset(this, 0, sizeof(*this)); }
};
struct Struct_ov024_021fdf04_5 {
    unsigned char unknown_0_[8];
    Struct_ov024_021fdf04_8* pMember_8_;
    unsigned char unknown_c_[0x7c - 0xc];
    Struct_ov024_021fdf04_8* enemies_7c_[8];
    int enemyCount_9c_;
    unsigned char unknown_a0_[0x64c - 0xa0];
    Struct_ov024_021fdf04_2* pAction_64c_;
};
struct Struct_ov024_021fdf04_6 { unsigned int unknown_0_0_ : 1; unsigned int unknown_0_1_ : 1; };
struct Struct_ov024_021fefea { unsigned char pickCount_0_; unsigned char unknown_1_; };
extern const Struct_ov024_021fefea data_ov024_021fefea[];

extern "C" int func_02053c6c(unsigned char*);
extern "C" void* GetActionTables_020797dc();
extern "C" void func_ov024_021f8bd8(Struct_ov024_021fdf04_5*, float*, Struct_ov024_021fdf04_8*, Struct_ov024_021fdf04_2*);
extern "C" void __clear(void*, int);
struct Struct_ov024_021fa7ec_7;
extern "C" int func_ov024_021fb460(Struct_ov024_021fa7ec_7*);
struct Struct_ov024_021fa7ec_8;
extern "C" int func_ov024_021fb478(Struct_ov024_021fa7ec_8*);
extern "C" float func_020748d0(int arg0);
extern "C" float func_020748a8(int arg0);
extern "C" float GetStanceDamageMultiplier_02074938(int stance);
extern "C" int HasPincushion_ov024_021e67b0(GameObject*);
extern "C" float func_ov024_021f875c(Struct_ov024_021fdf04_5*, Struct_ov024_021fdf04_8*, Struct_ov024_021fdf04_2*, int);
extern "C" int IsAsleep_020882f8(unsigned char*);
struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(Struct_ov024_021da670_7*);
struct Struct_ov024_021dced0_2;
extern "C" int IsSpellcastingBlocked_ov024_021dd010(Struct_ov024_021dced0_2*);
struct Struct_ov024_021de124;
extern "C" int IsConfused_ov024_021de25c(Struct_ov024_021de124*);
struct Struct_ov024_021da670_8;
extern "C" int IsInactive_ov024_021da9c8(Struct_ov024_021da670_8*);
struct Struct_021fa76c;
extern "C" int IsAbleToAct_ov024_021fa76c(Struct_021fa76c*);
extern "C" void AppendActionEffect_ov024_021f6a1c(ActionEffectList_ov024_021f6a1c*, void*);
extern "C" void RankCandidateAction_ov024_021f9874(Struct_ov024_021fdf04_5*, ActionEffectList_ov024_021f6a1c*, int, int);

// USA: EvaluateEnemyStatusAction_ov024_021fdf04
extern "C" ARM void EvaluateEnemyStatusAction_ov024_021fdf04(Struct_ov024_021fdf04_5* tacticAI, int statusEffect) {
    Struct_ov024_021fdf04_8* actor = tacticAI->pMember_8_;
    func_02053c6c((unsigned char*)actor);
    GetActionTables_020797dc();

    Struct_ov024_021fdf04_2* action = tacticAI->pAction_64c_;
    if (action->targetSide_9_0_ == 2) return;

    float baseChance = 1.0f;
    func_ov024_021f8bd8(tacticAI, &baseChance, actor, action);

    int enemyCount = tacticAI->enemyCount_9c_;
    float chances[8];
    Struct_ov024_021fdf04_8** enemies = tacticAI->enemies_7c_;
    __clear(chances, sizeof(chances));

    for (int i = 0; i < enemyCount; i++) {
        Struct_ov024_021fdf04_8* enemy = enemies[i];
        float chanceFactor = 1.0f;
        float enemyBaseChance = baseChance;

        if (action->flags_10_ & 1) {
            if (func_ov024_021fb460((Struct_ov024_021fa7ec_7*)enemy) && action->effectType_18_5_ != 2) {
                chanceFactor = chanceFactor * func_020748d0((signed char)enemy->pCurrentStats_138_->spellResistanceBuff_5a_2_);
            }
        }
        if (action->flags_10_ & 4) {
            if (func_ov024_021fb478((Struct_ov024_021fa7ec_8*)enemy)) {
                chanceFactor = chanceFactor * func_020748a8((signed char)enemy->pCurrentStats_138_->breathResistanceBuff_5a_5_);
            }
        }
        if (action->flags_10_ & 0x10) {
            if (enemy->pCurrentStats_138_->stance_21_ <= 3) {
                chanceFactor = chanceFactor * GetStanceDamageMultiplier_02074938((signed char)enemy->pCurrentStats_138_->stance_21_);
            } else if (HasPincushion_ov024_021e67b0((GameObject*)enemy)) {
                chanceFactor = chanceFactor * GetStanceDamageMultiplier_02074938(1);
            }
        }
        chanceFactor = chanceFactor * func_ov024_021f875c(tacticAI, enemy, action, 1);
        chances[i] = enemyBaseChance * chanceFactor;
    }

    int targetScope = action->targetScope_17_4_;
    if (targetScope == 5) {
        unsigned char* scopeChoiceBytes = actor->pPartyMemberData_150_ + 0x2f4;
        if (scopeChoiceBytes) {
            Struct_ov024_021fdf04_6* scopeChoice = (Struct_ov024_021fdf04_6*)scopeChoiceBytes;
            if (scopeChoice->unknown_0_1_) targetScope = 3;
            else if (scopeChoice->unknown_0_0_) targetScope = 4;
            else targetScope = 2;
        }
    }
    if (targetScope != 2 && targetScope != 4 && targetScope != 3) return;

    unsigned int pickMode = action->pickMode_1d_6_;
    unsigned char pickCount;
    unsigned char isRandomPick;
    if (pickMode <= 11) {
        isRandomPick = data_ov024_021fefea[pickMode].unknown_1_;
        pickCount = data_ov024_021fefea[pickMode].pickCount_0_;
    } else {
        return;
    }

    ActionEffectList_ov024_021f6a1c effects;
    memset(&effects, 0, sizeof(effects));
    Struct_ov024_021fdf04_4 effect;

    int groupEnemyCount = 0;
    int isRankingSkipped = 0;

    for (long i = 0; i < tacticAI->enemyCount_9c_; i++) {
        int hasEnoughChance = 1;
        groupEnemyCount++;
        Struct_ov024_021fdf04_8* enemy = enemies[i];

        if (action->flags_10_ & 0x400) {
            if (enemy->pCurrentStats_138_->statusFlags_14_ & 0x200) isRankingSkipped = 1;
        }
        if (chances[i] < 30.0f) hasEnoughChance = 0;

        if (hasEnoughChance) {
            int kind = 5;
            int isNeeded = 0;
            int isAbleTargetRequired = 0;
            float minChance = 33.3f;

            if (statusEffect == 4) {
                if (IsAsleep_020882f8((unsigned char*)enemy->pCurrentStats_138_) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
                minChance = 35.0f;
            } else if (statusEffect == 5) {
                if ((enemy->pCurrentStats_138_->statusFlags_14_ & 0x40) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
                minChance = 35.0f;
            } else if (statusEffect == 3) {
                if (IsParalysed_ov024_021da9b0((Struct_ov024_021da670_7*)enemy) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
            } else if (statusEffect == 6) {
                if (IsSpellcastingBlocked_ov024_021dd010((Struct_ov024_021dced0_2*)enemy) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
            } else if (statusEffect == 7) {
                if (IsConfused_ov024_021de25c((Struct_ov024_021de124*)enemy) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
                minChance = 35.0f;
            } else if (statusEffect == 8) {
                if (IsInactive_ov024_021da9c8((Struct_ov024_021da670_8*)enemy) == 0) isNeeded = 1;
                isAbleTargetRequired = 1;
                if (action->amount_30_ == 2) {
                    Struct_ov024_021fdf04_7* monsterData = enemy->pMonsterData_144_;
                    if (monsterData != 0) {
                        if (monsterData->unknown_b_3_) isNeeded = 0;
                    }
                }
                minChance = 50.0f;
            } else if (statusEffect == 9) {
                if (chances[i] >= 30.0f) isNeeded = 1;
                kind = 2;
            } else if (statusEffect == 0x11) {
                Struct_ov024_021fdf04* stats = enemy->pCurrentStats_138_;
                if (stats->attackBuff_58_0_ >= -1) isNeeded = 1;
                if (stats->primaryStats_0_.attack <= 40) isNeeded = 0;
                kind = 5;
            } else if (statusEffect == 0x12) {
                Struct_ov024_021fdf04* stats = enemy->pCurrentStats_138_;
                if (stats->defenseBuff_58_3_ >= -1) isNeeded = 1;
                if (stats->primaryStats_0_.defense <= 20) isNeeded = 0;
                kind = 5;
            } else if (statusEffect == 0x13) {
                Struct_ov024_021fdf04* stats = enemy->pCurrentStats_138_;
                if (stats->agilityBuff_58_6_ >= -1) isNeeded = 1;
                if (stats->primaryStats_0_.agility <= 40) isNeeded = 0;
                kind = 5;
            } else if (statusEffect == 0x14) {
                Struct_ov024_021fdf04* stats = enemy->pCurrentStats_138_;
                if (stats->magicalMightBuff_59_4_ >= -1) isNeeded = 1;
                if ((unsigned short)stats->primaryStats_0_.magicalMight <= 100) isNeeded = 0;
                kind = 5;
            } else if (statusEffect == 0x15) {
                Struct_ov024_021fdf04* stats = enemy->pCurrentStats_138_;
                if (stats->magicalMendingBuff_59_7_ >= -1) isNeeded = 1;
                if ((unsigned short)stats->primaryStats_0_.magicalMending <= 100) isNeeded = 0;
                kind = 5;
            } else if (statusEffect == 0x16) {
                if (enemy->pCurrentStats_138_->spellResistanceBuff_5a_2_ >= -1) isNeeded = 1;
                kind = 5;
            }

            if (!isAbleTargetRequired || IsAbleToAct_ov024_021fa76c((Struct_021fa76c*)enemy)) {
                if (chances[i] < minChance) isNeeded = 0;
                if (isNeeded) {
                    effect.amount_0_ = action->amount_30_;
                    effect.unknown_6_ = i;
                    effect.unknown_4_ = statusEffect;
                    effect.unknown_5_ = 1;
                    effect.unknown_7_ = chances[i];
                    effect.kind_8_ = kind;
                    effect.unknown_9_.pickCount_0_0_ = pickCount;
                    effect.unknown_9_.unknown_0_6_ = isRandomPick;
                    AppendActionEffect_ov024_021f6a1c(&effects, &effect);
                }
            } else {
                continue;
            }
        }

        int isGroupEnd = 0;
        if (i == tacticAI->enemyCount_9c_ - 1) isGroupEnd = 1;
        else if (targetScope == 2) isGroupEnd = 1;
        else if (targetScope == 4) {
            if (enemy->inline_ov024_021fdf04() != enemies[(int)i + 1]->inline_ov024_021fdf04()) isGroupEnd = 1;
        }
        if (!isGroupEnd) continue;
        if (groupEnemyCount >= 2) {
            if (isRandomPick) isRankingSkipped = 1;
        }
        if (groupEnemyCount <= 1) isRandomPick = 0;
        if (!isRankingSkipped) {
            int targetIndex = (unsigned char)enemy->objectIndex_4_;
            int targetGroup = enemy->inline_ov024_021fdf04();
            if (targetScope == 4) targetIndex = 0xff;
            else if (targetScope == 3) { targetIndex = 0xff; targetGroup = targetIndex; }
            RankCandidateAction_ov024_021f9874(tacticAI, &effects, targetGroup, targetIndex);
        }
        memset(&effects, 0, sizeof(effects));
        groupEnemyCount = 0;
        isRankingSkipped = 0;
    }
}
