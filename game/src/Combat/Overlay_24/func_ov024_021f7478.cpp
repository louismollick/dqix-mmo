#include <globaldefs.h>
#include "Resource/ActionDataTables.h"

#include "Combat/BattleSkillEligibility.h"
#include "std_library_functions.h"
#include "Combat/Main/BattleList.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
};
struct Struct_0203d028_3 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};

struct Struct_02010088;
struct Random;
struct Struct_ov000_02171968;
struct Struct_ov000_02171640;

struct Struct_ov024_021f68c8 {
    short unknown_0_;
    char unknown_2_;
    char unknown_3_;
    float unknown_4_;
    char unknown_8_[4];
};

struct Struct_ov024_021f7478_8 {
    char unknown_0_[0x3b];
    unsigned char unknown_3b_0_ : 3;
    unsigned char isCoupDeGraceReady_3b_3_ : 1;
};

struct Struct_ov024_021f7478_9 {
    char unknown_0_[0x18];
    unsigned short actionIds_18_[6];
    char unknown_24_[0x48];
    unsigned char susceptibility_6c_[7];
};

struct Struct_ov024_021f7478_10 {
    char unknown_0_[2];
    short unknown_2_;
    short objectIndex_4_;
    char unknown_6_[0x12e];
    struct BaseCombatStats* pBaseStats_134_;
    struct ModifiableCombatStats* pCurrentStats_138_;
#if defined(jpn)
    char unknown_13c_[8];
    unsigned char* pPartyMemberData_150_;
    struct Struct_ov024_021f7478_9* pMonsterData_148_;
    char unknown_14c_[0x30];
#else
    char unknown1_13c_[0xc];
    struct Struct_ov024_021f7478_9* pMonsterData_148_;
    char unknown1_14c_[4];
    unsigned char* pPartyMemberData_150_;
    char unknown_154_[0x28];
#endif
    unsigned char groupIndex_17c_;
};

struct Struct_ov024_021f7478 {
    int unknown_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int unknown_8_0_ : 8;
    unsigned int targetSide_9_0_ : 2;
    unsigned int unknown_9_2_ : 12;
    unsigned int attribute_a_6_ : 5;
    unsigned int isTacticAIUseAllowed_b_3_ : 1;
    unsigned int unknown_b_4_ : 4;
    int unknown_c_;
    unsigned int flags_10_;
    int unknown_14_;
    unsigned int addedEffect_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
};

struct Struct_ov024_021f7478_2 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 19;
    unsigned int unknown_a_3_ : 1;
    unsigned int unknown_a_4_ : 12;
    char unknown_c_[0xa];
    unsigned short actionId_16_;
    short itemId_18_;
};

struct Struct_ov024_021f7478_3 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    char unknown_2_[4];
    unsigned char enemySlots_6_[8];
    unsigned char enemyCount_e_0_ : 4;
    char unknown_f_[9];
};

struct Struct_ov024_021f7478_4 {
    char unknown_0_[0x25];
    unsigned char isLegacyMapBoss_25_;
};

struct Struct_ov024_021f7478_5 {
    char unknown_0_[0x8e18];
    unsigned char* pBattleSetup_8e18_;
};

struct Struct_ov024_021f7478_6 {
    unsigned short actionId_0_;
    signed char itemIndex_2_;
    unsigned char unknown_3_;
};

struct Struct_ov024_021f7478_7 {
    char* pBattle_0_;
    short memberIndex_4_;
    unsigned char tactic_6_;
    unsigned char isPreTurnCheck_7_;
    struct Struct_ov024_021f7478_10* pMember_8_;
    int estimatedAttackCount_c_;
    unsigned char isOptionEnabled_10_[0x15];
    char unknown_25_[3];
    const unsigned char* pOptionTable_28_;
    char unknown_2c_[4];
    float randomWeight_30_;
    char unknown_34_[0x10];
    float relativeAttack_44_[4];
    unsigned char optionWeights_54_[0x15];
    unsigned char enemyActionFlags_69_[9];
    char unknown_72_[2];
    int partyMemberCount_74_;
    int livingPartyMemberCount_78_;
    struct Struct_ov024_021f7478_10* enemies_7c_[8];
    int enemyCount_9c_;
    unsigned char groupEnemyIndices_a0_[3][8];
    int groupEnemyCount_b8_[3];
    int estimatedEnemyHP_c4_[8];
    float actorDamage_e4_[8];
    int memberHP_104_[4];
    float memberHPRatio_114_[4];
    float unknown_124_;
    int lowestHPMemberIndex_128_;
    int firstDeadMemberIndex_12c_;
    int nearDeathMemberCount_130_;
    int lowHPMemberCount_134_;
    unsigned char unknown_138_;
    unsigned char hasMultipleLowHPMembers_139_;
    char unknown_13a_[2];
    int highestSusceptibility_13c_[6];
    int lowestSusceptibility_154_[6];
    int unknown_16c_;
    float blendWeight_170_;
    int candidateCount_174_;
    struct Struct_ov024_021f7478_6 candidates_178_[0x80];
    struct Struct_ov024_021f68c8 unknown_378_[4];
    struct Struct_ov024_021f68c8 rankings_3a8_[14][4];
    void* unknown_648_;
    void* unknown_64c_;
    int unknown_650_;
    unsigned char weaponAttribute_654_;
};

extern "C" void func_ov024_021f68c8(struct Struct_ov024_021f68c8* arg0);
extern "C" struct Struct_ov024_021f7478_10* GetEnemyByID_ov000_021536f8(int battle, int index);
struct Struct_ov024_021f7478_10* GetCombatantByID(int unused, int id);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov024_021e6798(GameObject* combatant);
extern "C" float GetHPRatio_ov024_021db358(struct Struct_ov024_021f7478_10* combatant);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void __clear(void* arg0, int arg1);
extern "C" double RoundDownDouble_02008f5c(double);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int func_ov000_02159cb4(int arg0, int arg1);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* FindPartyMemberPanel_ov024_021f69b4(char* battleUI, int memberIndex);
extern "C" int CountPanelAbilities_ov000_021719c0(struct Struct_ov000_02171968* panel);
extern "C" void UpdatePanelUsableAbilities_ov000_0217c32c(void* panel);
extern "C" int func_ov000_0217c4e8(void* arg0, int arg1);
extern "C" struct Struct_ov024_021f7478* GetPanelAbility_ov000_0217199c(void* panel, int index);
extern "C" int CountPanelSpells_ov000_02171698(struct Struct_ov000_02171640* panel);
extern "C" struct Struct_ov024_021f7478* GetPanelSpell_ov000_02171674(void* panel, int index);
extern "C" int CountPanelItems_ov000_02171bc0(void* panel);
extern "C" struct Struct_ov024_021f7478_2* GetPanelItem_ov000_02171b9c(void* panel, int itemIndex);
extern "C" struct Struct_ov024_021f7478* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int GetEquippedWeaponAttributeCode_02085748(unsigned char* memberData);
float NextRandomFloat01(struct Random* rng);
int NextRandomMax(struct Random* rng, int max);
int NextRandomBetween(struct Random* rng, int lo, int hi);
float NextRandomFloatBetween(struct Random* rng, float lo, float hi);

extern unsigned char data_ov024_02200154[];
extern const signed char data_ov024_021fefb0[];
extern const unsigned char data_ov024_021ff084[];
extern const unsigned char data_ov024_021ff0d8[];
extern const unsigned char data_ov024_021ff12c[];
extern const unsigned char data_ov024_021ff180[];

static inline unsigned short inline_ov000_0215cd44(struct Struct_ov024_021f7478_10* arg0) { return arg0->pCurrentStats_138_->primaryStats.currHP; }
static inline unsigned short inline_ov024_021dc700(struct Struct_ov024_021f7478_10* arg0) { return arg0->pCurrentStats_138_->primaryStats.maxHP; }
static inline unsigned short inline_ov024_021d8ad8_2(struct Struct_ov024_021f7478_10* arg0) { return arg0->pCurrentStats_138_->primaryStats.attack; }
static inline unsigned short inline_ov024_021d8ad8_3(struct Struct_ov024_021f7478_10* arg0) { return arg0->pCurrentStats_138_->primaryStats.defense; }

static inline int inline_02000c9c_8(unsigned short arg0, unsigned short arg1, float arg2) {
    return (int)(0.1f * (float)arg1 + arg2 * (float)arg0);
}

static inline float inline_ov024_021f7478(unsigned short arg0, unsigned short arg1) {
    return ((float)arg0 - (float)arg1 / 2.0f) / 2.0f;
}

static inline float inline_ov024_021f7478_2(int arg0, unsigned short arg1) {
    return ((float)arg0 - (float)arg1 / 2.0f) / 2.0f;
}

// USA: PrepareTacticAI_ov024_021f7478
extern "C" ARM void PrepareTacticAI_ov024_021f7478(struct Struct_ov024_021f7478_7* tacticAI) {
#if defined(jpn)
 enum { Enum_ov024_021f7478_9196=0x240c };
#else
 enum { Enum_ov024_021f7478_9196=0x23ec };
#endif
    int strongestDamage[8];
    int averageDamage[8];
    short partyIndices[4];
    short livingPartyIndices[4];
    unsigned char groupSusceptibility[6];
    int i;
    const unsigned char* optionTable;
    unsigned char enableChance;
    unsigned char attacksPerMemberTenths;

    tacticAI->blendWeight_170_ = 0.4f;
    tacticAI->candidateCount_174_ = 0;
    func_ov024_021f68c8(tacticAI->unknown_378_);
    for (int i = 0; i < 14; i++) {
        func_ov024_021f68c8(tacticAI->rankings_3a8_[i]);
    }

    GameState* gameState = GameState::GetInstance();
    tacticAI->pMember_8_ = (struct Struct_ov024_021f7478_10*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, tacticAI->memberIndex_4_);
    memset(tacticAI->groupEnemyCount_b8_, 0, 0xc);

    int groupEnemyCount;
    int j;
    struct Struct_ov024_021f7478_3* groups = (struct Struct_ov024_021f7478_3*)(tacticAI->pBattle_0_ + 0x81b0);
    for (i = 0; i < groups->enemyGroupCount_1_4_; i++) {
        groupEnemyCount = 0;
        for (j = 0; j < groups[i].enemyCount_e_0_; j++) {
            struct Struct_ov024_021f7478_10* enemy = GetEnemyByID_ov000_021536f8((int)tacticAI->pBattle_0_, (short)(groups[i].enemySlots_6_[j] + 0xc0));
            if (enemy == 0) continue;
            if (IsDead_02010088((struct Struct_02010088*)enemy)) continue;
            if (HasLeftBattle_ov024_021e6798((GameObject*)enemy)) continue;
            tacticAI->enemies_7c_[tacticAI->enemyCount_9c_] = enemy;
            tacticAI->groupEnemyIndices_a0_[i][groupEnemyCount] = tacticAI->enemyCount_9c_;
            tacticAI->estimatedEnemyHP_c4_[tacticAI->enemyCount_9c_] = enemy->pCurrentStats_138_->primaryStats.currHP;
            if (tacticAI->tactic_6_ == 0) {
                if (GetHPRatio_ov024_021db358(enemy) <= 1.0f) {
                    {
                    unsigned short currHP = inline_ov000_0215cd44(enemy);
                    unsigned short maxHP = inline_ov024_021dc700(enemy);
                    tacticAI->estimatedEnemyHP_c4_[tacticAI->enemyCount_9c_] = (int)(0.9f * maxHP + 0.1f * currHP);
                    }
                }
            } else {
                if (GetHPRatio_ov024_021db358(enemy) <= 0.33333f) {
                    unsigned short currHP = inline_ov000_0215cd44(enemy);
                    unsigned short maxHP = inline_ov024_021dc700(enemy);
                    int estimatedHP = (int)(0.3f * maxHP + 0.1f * currHP);
                    if (estimatedHP > tacticAI->estimatedEnemyHP_c4_[i]) {
                        tacticAI->estimatedEnemyHP_c4_[tacticAI->enemyCount_9c_] = estimatedHP;
                    }
                }
            }
            tacticAI->enemyCount_9c_++;
            groupEnemyCount++;
        }
        tacticAI->groupEnemyCount_b8_[i] = groupEnemyCount;
    }

    tacticAI->partyMemberCount_74_ = CollectPartyCombatantIndices_ov000_0215e9fc((int)tacticAI->pBattle_0_, partyIndices, 4, 0);
    tacticAI->livingPartyMemberCount_78_ = CollectPartyCombatantIndices_ov000_0215e9fc((int)tacticAI->pBattle_0_, livingPartyIndices, 4, 1);

    int highestAttack = 0;
    tacticAI->lowestHPMemberIndex_128_ = 0;
    tacticAI->firstDeadMemberIndex_12c_ = -1;
    tacticAI->hasMultipleLowHPMembers_139_ = 0;
    tacticAI->nearDeathMemberCount_130_ = 0;
    tacticAI->lowHPMemberCount_134_ = 0;
    for (long i = 0; i < 4; i++) {
        tacticAI->memberHPRatio_114_[i] = 1.0f;
        if (!IsPartyMemberInBattle_020a35e0(((struct Struct_ov024_021f7478_5*)tacticAI->pBattle_0_)->pBattleSetup_8e18_, i)) continue;
        struct Struct_ov024_021f7478_10* member = GetCombatantByID((int)tacticAI->pBattle_0_, (short)i);
        if (member == 0) continue;
        tacticAI->memberHPRatio_114_[i] = GetHPRatio_ov024_021db358(member);
        tacticAI->memberHP_104_[i] = member->pCurrentStats_138_->primaryStats.currHP;
        if (IsDead_02010088((struct Struct_02010088*)member)) {
            if (tacticAI->firstDeadMemberIndex_12c_ < 0) tacticAI->firstDeadMemberIndex_12c_ = i;
            tacticAI->memberHPRatio_114_[i] = 1.0f;
            continue;
        }
        if (tacticAI->memberHPRatio_114_[i] < tacticAI->memberHPRatio_114_[tacticAI->lowestHPMemberIndex_128_]) tacticAI->lowestHPMemberIndex_128_ = i;
        if (tacticAI->memberHPRatio_114_[i] <= 0.08f) tacticAI->nearDeathMemberCount_130_++;
        if (tacticAI->memberHPRatio_114_[i] <= 0.25f) tacticAI->lowHPMemberCount_134_++;
        if (highestAttack < member->pCurrentStats_138_->primaryStats.attack) highestAttack = member->pCurrentStats_138_->primaryStats.attack;
    }
    if (tacticAI->lowHPMemberCount_134_ >= 2) tacticAI->hasMultipleLowHPMembers_139_ = 1;

    struct Struct_ov024_021f7478_10* actor = (struct Struct_ov024_021f7478_10*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, tacticAI->memberIndex_4_);
    memset(tacticAI->actorDamage_e4_, 0, 0x20);
    for (int i = 0; i < tacticAI->enemyCount_9c_; i++) {
        float damage = inline_ov024_021f7478(inline_ov024_021d8ad8_2(actor), inline_ov024_021d8ad8_3(tacticAI->enemies_7c_[i]));
        if (damage < 1.0f) damage = 1.0f;
        tacticAI->actorDamage_e4_[i] = damage;
    }

    __clear(strongestDamage, 0x20);
    __clear(averageDamage, 0x20);
    for (int i = 0; i < tacticAI->enemyCount_9c_; i++) {
        float damage = inline_ov024_021f7478_2(highestAttack, inline_ov024_021d8ad8_3(tacticAI->enemies_7c_[i]));
        if (damage < 1.0f) damage = 1.0f;
        strongestDamage[i] = (int)damage;
        averageDamage[i] = (int)(((float)strongestDamage[i] + tacticAI->actorDamage_e4_[i]) / 2.0f);
    }

    int estimatedAttackCount = 0;
    int enemyCount = tacticAI->enemyCount_9c_;
    for (int i = 0; i < enemyCount; i++) {
        estimatedAttackCount += (int)(float)RoundDownDouble_02008f5c((double)((float)tacticAI->estimatedEnemyHP_c4_[i] / (0.5f + 0.9375f * (float)averageDamage[i]))) + 1;
    }
    tacticAI->estimatedAttackCount_c_ = estimatedAttackCount;

    func_02053c6c((unsigned char*)actor);
    tacticAI->candidateCount_174_ = 0;
    struct Struct_ov024_021f7478_6* candidates = tacticAI->candidates_178_;
    GetZone3D_02012fe4();
    struct Struct_ov024_021f7478_6* entry = &candidates[tacticAI->candidateCount_174_];
    entry->actionId_0_ = 1;
    entry->itemIndex_2_ = -1;
    entry->unknown_3_ = 0;
    tacticAI->candidateCount_174_++;

    if (((struct Struct_ov024_021f7478_8*)actor->pCurrentStats_138_)->isCoupDeGraceReady_3b_3_) {
        int vocationActionId = func_ov000_02159cb4((int)tacticAI->pBattle_0_, actor->objectIndex_4_);
        if (vocationActionId != 0) {
            struct Struct_ov024_021f7478_6* vocationEntry = &candidates[tacticAI->candidateCount_174_];
            vocationEntry->actionId_0_ = vocationActionId;
            vocationEntry->itemIndex_2_ = -1;
            vocationEntry->unknown_3_ = 0;
            tacticAI->candidateCount_174_++;
        }
    }

    void* panel = FindPartyMemberPanel_ov024_021f69b4((char*)GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130()), tacticAI->memberIndex_4_);
    int count = CountPanelAbilities_ov000_021719c0((struct Struct_ov000_02171968*)panel);
    if (count > 0) {
        if (data_ov024_02200154[tacticAI->memberIndex_4_] == 0) {
            UpdatePanelUsableAbilities_ov000_0217c32c(panel);
            data_ov024_02200154[tacticAI->memberIndex_4_] = 1;
        }
        for (int i = 0; i < count; i++) {
            if (!func_ov000_0217c4e8(panel, i)) continue;
            struct Struct_ov024_021f7478* ability = GetPanelAbility_ov000_0217199c(panel, i);
            if (ability == 0) continue;
            if (!ability->isTacticAIUseAllowed_b_3_) continue;
            struct Struct_ov024_021f7478_6* abilityEntry = &candidates[tacticAI->candidateCount_174_];
            abilityEntry->actionId_0_ = ability->id_4_0_;
            abilityEntry->itemIndex_2_ = -1;
            abilityEntry->unknown_3_ = 0;
            tacticAI->candidateCount_174_++;
            if (tacticAI->candidateCount_174_ == 0x80) return;
        }
    }

    count = CountPanelSpells_ov000_02171698((struct Struct_ov000_02171640*)panel);
    for (int i = 0; i < count; i++) {
        struct Struct_ov024_021f7478* spell = GetPanelSpell_ov000_02171674(panel, i);
        if (spell == 0) continue;
        if (!spell->isTacticAIUseAllowed_b_3_) continue;
        struct Struct_ov024_021f7478_6* spellEntry = &candidates[tacticAI->candidateCount_174_];
        spellEntry->actionId_0_ = spell->id_4_0_;
        spellEntry->itemIndex_2_ = -1;
        spellEntry->unknown_3_ = 0;
        tacticAI->candidateCount_174_++;
        if (tacticAI->candidateCount_174_ == 0x80) return;
    }

    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    int itemCount = CountPanelItems_ov000_02171bc0(panel);
    for (int i = 0; i < itemCount; i++) {
        struct Struct_ov024_021f7478_2* item = GetPanelItem_ov000_02171b9c(panel, i);
        if (item == 0) continue;
        if (item->itemId_18_ <= 0) continue;
        unsigned short actionId = item->actionId_16_;
        if (actionId == 0) continue;
        struct Struct_ov024_021f7478* action = FindActionData_02079e2c((char*)actionTables, (short)actionId);
        if (action == 0) continue;
        if (!action->isTacticAIUseAllowed_b_3_) continue;
        unsigned char var49 = item->unknown_a_3_ ? 1 : 0;
        struct Struct_ov024_021f7478_6* itemEntry = &candidates[tacticAI->candidateCount_174_];
        itemEntry->actionId_0_ = actionId;
        itemEntry->itemIndex_2_ = i;
        itemEntry->unknown_3_ = var49;
        tacticAI->candidateCount_174_++;
        if (tacticAI->candidateCount_174_ == 0x80) return;
    }

    tacticAI->weaponAttribute_654_ = 0;
    const signed char* pair = data_ov024_021fefb0;
    actor = (struct Struct_ov024_021f7478_10*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, tacticAI->memberIndex_4_);
    if (actor != 0) {
        for (; pair[0] != -1; pair += 2) {
            if (pair[1] == GetEquippedWeaponAttributeCode_02085748(actor->pPartyMemberData_150_)) {
                tacticAI->weaponAttribute_654_ = pair[0];
                break;
            }
        }
    }

    if (tacticAI->isPreTurnCheck_7_ != 0) return;

    memset(tacticAI->enemyActionFlags_69_, 0, 9);
    for (int i = 1; i <= 5; i++) {
        tacticAI->lowestSusceptibility_154_[i] = 0xff;
        tacticAI->highestSusceptibility_13c_[i] = 0;
    }

    ActionTables_02108e10* enemyActionTables = GetActionTables_020797dc();
    for (int i = 0; i < tacticAI->enemyCount_9c_; i++) {
        struct Struct_ov024_021f7478_10* enemy = tacticAI->enemies_7c_[i];
        int groupIndex = enemy->groupIndex_17c_;
        if (groupIndex < 0) continue;
        if (groupIndex >= 3) continue;
        if (enemy->pMonsterData_148_ == 0) continue;
        struct Struct_ov024_021f7478_9* monsterData = enemy->pMonsterData_148_;
        for (int j = 0; j < 6; j++) {
            unsigned short actionId = monsterData->actionIds_18_[j];
            if (IsInGrotto_020117f0(gameState) && ((struct Struct_ov024_021f7478_4*)((struct Struct_ov024_021f7478_5*)tacticAI->pBattle_0_)->pBattleSetup_8e18_)->isLegacyMapBoss_25_ != 0) {
                char* detailedData = (char*)((ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + Enum_ov024_021f7478_9196))->GetDetailedData();
                short monsterId = enemy->unknown_2_;
                unsigned short alternateId = ((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->MaybeGetCurrentAlternateID();
                if (alternateId == monsterId) {
                    if (!((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->CanUseLevelUpMove(actionId)) continue;
                }
            }
            struct Struct_ov024_021f7478* action = FindActionData_02079e2c((char*)enemyActionTables, (short)actionId);
            if (action == 0) continue;
            if (action->flags_10_ & 1) tacticAI->enemyActionFlags_69_[3] = 1;
            if (action->targetSide_9_0_ == 1 || action->targetSide_9_0_ == 3) {
                if (action->flags_10_ & 0x400) {
                    if (action->effectType_18_5_ == 1) tacticAI->enemyActionFlags_69_[2] = 1;
                }
            }
            if (action->flags_10_ & 4) {
                tacticAI->enemyActionFlags_69_[4] = 1;
                if (action->effectType_18_5_ == 1) tacticAI->enemyActionFlags_69_[5] = 1;
            }
            if (action->attribute_a_6_ == 1) tacticAI->enemyActionFlags_69_[6] = 1;
            if (action->attribute_a_6_ == 2) tacticAI->enemyActionFlags_69_[7] = 1;
            if (action->effectType_18_5_ == 0x11 || action->addedEffect_18_0_ == 0x14 || action->effectType_18_5_ == 0x23) tacticAI->enemyActionFlags_69_[8] = 1;
        }
        groupSusceptibility[1] = monsterData->susceptibility_6c_[0];
        groupSusceptibility[2] = monsterData->susceptibility_6c_[1];
        groupSusceptibility[3] = monsterData->susceptibility_6c_[3] > monsterData->susceptibility_6c_[2] ? monsterData->susceptibility_6c_[3] : monsterData->susceptibility_6c_[2];
        groupSusceptibility[4] = monsterData->susceptibility_6c_[5] > monsterData->susceptibility_6c_[4] ? monsterData->susceptibility_6c_[5] : monsterData->susceptibility_6c_[4];
        groupSusceptibility[5] = monsterData->susceptibility_6c_[6];
        for (int j = 1; j <= 5; j++) {
            if (tacticAI->lowestSusceptibility_154_[j] > groupSusceptibility[j]) tacticAI->lowestSusceptibility_154_[j] = groupSusceptibility[j];
            if (tacticAI->highestSusceptibility_13c_[j] < groupSusceptibility[j]) tacticAI->highestSusceptibility_13c_[j] = groupSusceptibility[j];
        }
    }

    int highestBaseAttack = 1;
    for (int i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0(((struct Struct_ov024_021f7478_5*)tacticAI->pBattle_0_)->pBattleSetup_8e18_, i)) continue;
        struct Struct_ov024_021f7478_10* member = (struct Struct_ov024_021f7478_10*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (member == 0) continue;
        if (member->pBaseStats_134_->primaryStats.attack > highestBaseAttack) highestBaseAttack = member->pBaseStats_134_->primaryStats.attack;
    }
    for (int i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0(((struct Struct_ov024_021f7478_5*)tacticAI->pBattle_0_)->pBattleSetup_8e18_, i)) continue;
        struct Struct_ov024_021f7478_10* member = (struct Struct_ov024_021f7478_10*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (member == 0) continue;
        tacticAI->relativeAttack_44_[i] = (float)member->pBaseStats_134_->primaryStats.attack / (float)highestBaseAttack;
    }

    struct Random* rng = (struct Random*)tacticAI->pBattle_0_;
    NextRandomFloat01(rng);
    optionTable = data_ov024_021ff084;
    if (tacticAI->tactic_6_ == 1 || tacticAI->tactic_6_ == 4) {
        optionTable = data_ov024_021ff0d8;
    } else if (tacticAI->tactic_6_ == 2) {
        optionTable = data_ov024_021ff12c;
    } else if (tacticAI->tactic_6_ == 3) {
        optionTable = data_ov024_021ff180;
    }
    tacticAI->pOptionTable_28_ = optionTable;
    for (i = 0; i < 0x15; i++) {
        enableChance = optionTable[i * 4];
        attacksPerMemberTenths = optionTable[i * 4 + 1];
        if ((unsigned char)NextRandomMax(rng, 100) < enableChance) tacticAI->isOptionEnabled_10_[i] = 1;
        if (estimatedAttackCount < attacksPerMemberTenths * tacticAI->livingPartyMemberCount_78_ / 10) tacticAI->isOptionEnabled_10_[i] = 0;
    }
    for (int i = 0; i < 0x15; i++) {
        tacticAI->optionWeights_54_[i] = NextRandomBetween(rng, optionTable[i * 4 + 2], optionTable[i * 4 + 3]);
    }
    tacticAI->randomWeight_30_ = NextRandomFloatBetween(rng, 0.0f, 0.9f);
}
