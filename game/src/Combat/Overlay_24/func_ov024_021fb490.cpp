#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov024_021fb490 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_0_ : 8;
    unsigned int targetSide_9_0_ : 2;
    unsigned int unknown_9_2_ : 4;
    unsigned int damageId_9_6_ : 8;
    unsigned int unknown_a_6_ : 10;
    unsigned int unknown_c_;
    unsigned int flags_10_;
    unsigned int unknown_14_0_ : 28;
    unsigned int targetScope_17_4_ : 4;
    unsigned int unknown_18_;
    unsigned int unknown_1c_0_ : 14;
    unsigned int pickMode_1d_6_ : 5;
    unsigned int unknown_1e_3_ : 13;
};
struct Struct_ov024_021fb490_7 {
    unsigned char hitCount_0_0_ : 6;
    unsigned char isRandomPick_0_6_ : 1;
    unsigned char unknown_0_7_ : 1;
};
struct Struct_ov024_021fb490_8 {
    float amount_0_;
    unsigned char unknown_4_, isEnemyTarget_5_, targetIndex_6_, chance_7_, kind_8_;
    Struct_ov024_021fb490_7 unknown_9_;
    unsigned char unknown_a_[2];
};
struct ActionEffectList_ov024_021f6a1c {
    Struct_ov024_021fb490_8 unknown_0_[16];
    int count_c0_;
    float unknown_c4_;
    ActionEffectList_ov024_021f6a1c() { memset(this, 0, sizeof(*this)); }
};
struct Struct_ov024_021fb490_2 {
    unsigned char unknown_0_[0xa];
    unsigned short unknown_a_0_ : 12;
    unsigned short unknown_b_4_ : 1;
};
struct Struct_ov024_021fb490_3 {
    unsigned char unknown_0_[4];
    short objectIndex_4_;
    unsigned char unknown_6_[0x138 - 6];
    unsigned int* pCurrentStats_138_;
    unsigned char unknown_13c_[0x144 - 0x13c];
    struct Struct_ov024_021fb490_2* pMonsterData_144_;
    unsigned char unknown_148_[0x17c - 0x148];
    unsigned char unknown_17c_;
    unsigned char inline_ov024_021fb490() const { return unknown_17c_; }
};
struct Struct_ov024_021fb490_4 {
    unsigned char unknown_0_[0x3ec];
    int pCandidate_3ec_;
    Struct_ov024_021fb490* pAction_3f0_;
    unsigned char unknown_3f4_[5];
    unsigned char unknown_3f9_;
    unsigned char unknown_3fa_[2];
    ActionEffectList_ov024_021f6a1c* pEffects_3fc_;
    Struct_ov024_021fb490_8 effect_400_;
    Struct_ov024_021fb490_3* pTarget_40c_;
    int targetIndex_410_;
};
struct Struct_ov024_021fb490_5 {
    unsigned char unknown_0_[8];
    unsigned char* pMember_8_;
    unsigned char unknown_c_[0x2c - 0xc];
    unsigned char unknown_2c_;
    unsigned char unknown_2d_[0x34 - 0x2d];
    unsigned char unknown_34_;
    unsigned char unknown_35_[0x7c - 0x35];
    Struct_ov024_021fb490_3* enemies_7c_[8];
    int enemyCount_9c_;
    unsigned char unknown_a0_[0x25c - 0xa0];
    Struct_ov024_021fb490_4 evaluation_25c_;
};
struct Struct_ov024_021fb490_6 { unsigned int isGroupAttack_0_0_ : 1; unsigned int isAllEnemiesAttack_0_1_ : 1; };
struct Struct_ov024_021da670_6;
struct Struct_ov024_021dd028_5;

extern "C" int func_02053c6c(unsigned char*);
extern "C" void* GetActionTables_020797dc();
extern "C" void* FindActionDamageData_02079ee0(void*, int);
extern "C" float func_02074948(int);
extern "C" float _fmul(float, float);
extern "C" int _fgeq(float, float);
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);
extern "C" void AppendActionEffect_ov024_021f6a1c(ActionEffectList_ov024_021f6a1c*, void*);
extern "C" void func_ov024_021f8938(void*, float*, float*, int, void*, void*);
extern "C" void EstimateActionDamage_ov024_021fa7ec(void*, float*, float*, float*, int*, float, float, void*, void*, int);
extern "C" void func_ov024_021f8d80(void*, int*, void*, void*, int, float*, float*, int, void*);
extern "C" void CopyActionEffect_ov024_021f6a4c(void*, void*);
extern "C" void func_ov024_021fd858(void*);
extern "C" void RankCandidateAction_ov024_021f9874(void*, void*, int, int);

struct Struct_ov024_021ff002 {
    unsigned char pickCount_0_;
    unsigned char hitsPerPick_1_;
    unsigned char isRandomPick_2_;
};
extern const Struct_ov024_021ff002 gActionPickModes_ov024_021ff002[];

// USA: EvaluateDamageAction_ov024_021fb490
extern "C" ARM void EvaluateDamageAction_ov024_021fb490(Struct_ov024_021fb490_5* tacticAI) {
#if defined(jpn)
    enum { Enum_ov024_021fb490_336 = 0x144 };
#else
    enum { Enum_ov024_021fb490_336 = 0x150 };
#endif
    float averageDamages[8];
    float minimumDamages[8];
    float weightedDamages[8];
    Struct_ov024_021fb490* action;
    void* actionTables;
    int enemyCount;
    void* actionDamageData;
    unsigned char* member;
    Struct_ov024_021fb490_3** enemies;
    member = tacticAI->pMember_8_;
    func_02053c6c(tacticAI->pMember_8_);
    actionTables = GetActionTables_020797dc();
    action = tacticAI->evaluation_25c_.pAction_3f0_;
    int candidate = tacticAI->evaluation_25c_.pCandidate_3ec_;
    if (action->targetSide_9_0_ == 2) return;
    float givenAverageDamage;
    float givenMinimumDamage;
    int chainEnemyIndex;
    givenAverageDamage = 0;
    givenMinimumDamage = 0;
    chainEnemyIndex = -1;
    func_ov024_021f8938(tacticAI, &givenAverageDamage, &givenMinimumDamage, candidate, action, member);
    enemies = tacticAI->enemies_7c_;
    enemyCount = tacticAI->enemyCount_9c_;
    actionDamageData = FindActionDamageData_02079ee0(actionTables, action->damageId_9_6_);
    for (int i = 0; i < enemyCount; i++) {
        minimumDamages[i] = 0;
        weightedDamages[i] = 0;
        averageDamages[i] = 0;
        float* averageDamage = &averageDamages[i];
        float* minimumDamage = &minimumDamages[i];
        float* weightedDamage = &weightedDamages[i];
        Struct_ov024_021fb490_3* estimatedEnemy = enemies[i];
        if (!estimatedEnemy->pMonsterData_144_ || !estimatedEnemy->pMonsterData_144_->unknown_b_4_ || (action->flags_10_ & 0x1000000)) {
            EstimateActionDamage_ov024_021fa7ec(tacticAI, averageDamage, minimumDamage, weightedDamage, &chainEnemyIndex, givenAverageDamage, givenMinimumDamage, actionDamageData, estimatedEnemy, i);
        }
    }
    int targetScope = action->targetScope_17_4_;
    if (targetScope == 5) {
        char* scopeChoiceBytes = (char*)(*(int**)(member + Enum_ov024_021fb490_336)) + 0x2f4;
        if (scopeChoiceBytes) {
            Struct_ov024_021fb490_6* scopeChoice = (Struct_ov024_021fb490_6*)scopeChoiceBytes;
            if (scopeChoice->isAllEnemiesAttack_0_1_) targetScope = 3;
            else if (scopeChoice->isGroupAttack_0_0_) targetScope = 4;
            else targetScope = 2;
        }
    }
    if (targetScope != 2 && targetScope != 4 && targetScope != 3) return;
    unsigned int pickMode = action->pickMode_1d_6_;
    short pickCount;
    short hitsPerPick;
    unsigned char isRandomPick;
    int hitCount;
    if (pickMode <= 11) {
        pickCount = gActionPickModes_ov024_021ff002[pickMode].pickCount_0_;
        hitsPerPick = gActionPickModes_ov024_021ff002[pickMode].hitsPerPick_1_;
        hitCount = pickCount * hitsPerPick;
        isRandomPick = gActionPickModes_ov024_021ff002[pickMode].isRandomPick_2_;
    } else {
        return;
    }
    int bestTargetIndex = -1;
    if (targetScope == 2 && pickCount == 1) {
        func_ov024_021f8d80(tacticAI, &bestTargetIndex, action, tacticAI->enemies_7c_, tacticAI->enemyCount_9c_, weightedDamages, minimumDamages, hitCount, member);
    }
    ActionEffectList_ov024_021f6a1c effects;
    memset(&effects, 0, sizeof(effects));
    int groupEnemyCount = 0;
    int isRankingSkipped = 0;
    int falloffIndex = 0;
    int enemyIndex = 0;
    unsigned char hitCountByte = hitCount;
    for (; enemyIndex < tacticAI->enemyCount_9c_; enemyIndex++) {
        tacticAI->unknown_2c_ = 0;
        if (bestTargetIndex >= 0 && bestTargetIndex != enemyIndex) continue;
        if (chainEnemyIndex == enemyIndex) tacticAI->unknown_34_ = 1;
        groupEnemyCount++;
        Struct_ov024_021fb490_3* enemy = enemies[enemyIndex];
        if (action->flags_10_ & 0x400) {
            if (enemy->pCurrentStats_138_[0x14 / 4] & 0x200) isRankingSkipped = 1;
        }
        if (targetScope != 2 && (tacticAI->evaluation_25c_.pAction_3f0_->flags_10_ & 0x20000)) {
            weightedDamages[enemyIndex] = _fmul(weightedDamages[enemyIndex], func_02074948((signed char)falloffIndex));
            falloffIndex++;
        }
        Struct_ov024_021fb490_8 effect;
        effect.isEnemyTarget_5_ = 1;
        effect.chance_7_ = 100;
        effect.kind_8_ = 0;
        effect.amount_0_ = weightedDamages[enemyIndex];
        effect.targetIndex_6_ = enemyIndex;
        effect.unknown_9_.hitCount_0_0_ = hitCountByte;
        effect.unknown_9_.isRandomPick_0_6_ = isRandomPick;
        AppendActionEffect_ov024_021f6a1c(&effects, &effect);
        if (averageDamages[enemyIndex] >= 0.1f && !HasTension_ov024_021da998((Struct_ov024_021da670_6*)member) &&
            !HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)member)) {
            tacticAI->evaluation_25c_.pEffects_3fc_ = &effects;
            CopyActionEffect_ov024_021f6a4c(&tacticAI->evaluation_25c_.effect_400_, &effect);
            tacticAI->evaluation_25c_.pTarget_40c_ = enemy;
            tacticAI->evaluation_25c_.targetIndex_410_ = enemyIndex;
            func_ov024_021fd858(tacticAI);
        }
        int isGroupEnd = 0;
        if (enemyIndex == tacticAI->enemyCount_9c_ - 1) isGroupEnd = 1;
        else if (targetScope == 2) isGroupEnd = 1;
        else if (targetScope == 4) {
            if (enemy->inline_ov024_021fb490() != enemies[enemyIndex + 1]->inline_ov024_021fb490()) isGroupEnd = 1;
        }
        if (!isGroupEnd) continue;
        if (groupEnemyCount >= 2) {
            if (isRandomPick) isRankingSkipped = 1;
        }
        if (groupEnemyCount <= 1) isRandomPick = 0;
        if (!isRankingSkipped) {
            int targetIndex = (unsigned char)enemy->objectIndex_4_;
            int targetGroup = enemy->inline_ov024_021fb490();
            if (targetScope == 4) targetIndex = 0xff;
            else if (targetScope == 3) { targetIndex = 0xff; targetGroup = targetIndex; }
            RankCandidateAction_ov024_021f9874(tacticAI, &effects, targetGroup, targetIndex);
        }
        memset(&effects, 0, sizeof(effects));
        groupEnemyCount = 0;
        isRankingSkipped = 0;
        falloffIndex = 0;
    }
}
