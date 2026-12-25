#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define data_ov000_02182ff8 data_ov000_021840b0
#define data_ov000_02182fd4 data_ov000_0218408c
#endif

struct Struct_02070b6c_3;
struct Struct_0206f01c_2;
struct Struct_02048934 {
    unsigned char unknown_0_[0x2c];
    unsigned char baseStats_2c_[1];
};
struct Struct_02048850;
struct Struct_02048850_2;

struct Struct_ov000_021620f0_7 {
    unsigned short currHP_0_;
    unsigned short currMP_2_;
    unsigned short maxHP_4_;
    unsigned short maxMP_6_;
    unsigned char unknown_8_[0x1d];
    unsigned char nameSuffixIndex_25_;
    unsigned char unknown_26_[0xa4 - 0x26];

    unsigned char inline_ov000_021620f0_2() { return nameSuffixIndex_25_; }
};

struct Struct_ov000_021620f0_8 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0x134 - 0xac];
    unsigned char* pBaseStats_134_;
    Struct_ov000_021620f0_7* pCurrentStats_138_;
    unsigned char unknown_13c_[0xc];
    Struct_02048934* pMonsterBattleData_148_;
    unsigned char unknown_14c_[0x30];
    unsigned char groupIndex_17c_;
    unsigned char unknown_17d_[7];
    unsigned char isNextMonsterPending_184_;
    unsigned char unknown_185_;
    unsigned short nextMonsterId_186_;
    unsigned short maxHP_188_;
    unsigned short maxMP_18a_;
    unsigned char nextGroupIndex_18c_;
    unsigned char nameSuffixIndex_18d_;
    unsigned char unknown_18e_[2];
};

struct Struct_01ff91ac_8 { unsigned char unknown_0_[0x70]; };

struct Struct_ov000_021620f0 {
    unsigned char unknown_0_[0x158];
    Struct_ov000_021620f0_7 enemyCurrentStats_158_[8];
    unsigned char monsterTable_678_[0xc];
    unsigned char monsterBattleDataTable_684_[0xc];
};

struct Struct_ov000_021620f0_2 {
    unsigned short monsterId_0_;
    unsigned char enemySlots_2_[8];
    unsigned char enemyCount_a_0_ : 4;
    unsigned char aliveEnemyCount_a_4_ : 4;
    unsigned char unknown_b_[2];
    unsigned char unknown_d_[8];
    unsigned char unknown_15_;
    unsigned char unknown_16_[2];
};

struct Struct_ov000_021620f0_3 {
    unsigned char nextNameSuffix_0_;
    unsigned char unknown_1_;
    unsigned short monsterId_2_;
    unsigned int usedNameSuffixes_4_;
};

struct Struct_ov000_021620f0_4 {
    unsigned char enemyCount_0_;
    unsigned char aliveEnemyCount_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    unsigned char monsterKindCount_1_6_ : 2;
    unsigned short leadMonsterId_2_;
    Struct_ov000_021620f0_2 enemyGroups_4_[3];
    Struct_ov000_021620f0_3 monsterKinds_4c_[4];
};

struct Struct_ov000_021620f0_5 {
    Random unknown_0_;
    unsigned char unknown_20_[0x81b0 - sizeof(Random)];
    Struct_ov000_021620f0_4 encounter_81b0_;

    Random* inline_ov000_021620f0() { return &unknown_0_; }
};

struct Struct_ov000_021620f0_6 {
#if defined(jpn)
    unsigned char unknown_0_[0x218];
    Struct_ov000_021620f0_5* pBattle_29c_;
    Struct_ov000_021620f0* pBattleSetup_2a0_;
    unsigned char unknown_220_[0xe44 - 0x220];
    unsigned short currentZoneID_ec8_;
    unsigned char unknown_e46_[0x6014 - 0xe46];
#else
    unsigned char unknown1_0_[0x29c];
    Struct_ov000_021620f0_5* pBattle_29c_;
    Struct_ov000_021620f0* pBattleSetup_2a0_;
    unsigned char unknown_2a4_[0xec8 - 0x2a4];
    unsigned short currentZoneID_ec8_;
    unsigned char unknown_eca_[0x5e24 - 0xeca];
#endif
    Struct_ov000_021620f0_8 enemies_5e24_[8];
    Struct_01ff91ac_8 enemyBattleStates_6aa4_[8];
};

extern "C" void* func_0202ae18(void);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
struct Struct_ov000_02161e30_3;
extern "C" void func_ov000_021620d8(Struct_ov000_02161e30_3*);
extern "C" Struct_02048934* FindMonsterBattleData_02070fd0(Struct_02070b6c_3* table, int monsterId);
extern "C" Struct_02048850_2* FindMonsterData_0206f4f0(Struct_0206f01c_2* monsterTable, int monsterId);
extern "C" void func_ov000_02167c28(unsigned char* arg0, int arg1);
extern "C" int func_ov000_02161bb8(unsigned char* arg0);
extern "C" void InitModifiableCombatStats_020891cc(void* stats);
extern "C" void InitEnemyCombatStats_02089630(void* currentStats, void* baseStats, int isMaxHPFixed);
extern "C" void SetCombatantBattleState_02049c88(void* combatant, void* battleState);
extern "C" void SetGameObjectByIndex_0200fd38(GameState* gameState, int index, GameObject* object);
extern "C" void func_ov000_02161274(GameObject* arg0);
extern "C" void func_02048934(void* arg0, Struct_02048934* arg1, Random* arg2);
extern "C" void func_ov000_02161bec(unsigned char* arg0);
extern "C" void InitEnemy_02048614(unsigned char* enemy);
extern "C" void SetEnemyMonsterData_02048850(Struct_02048850* enemy, Struct_02048850_2* monsterData);
extern "C" void BuildEnemyName_020488ec(char* enemy);
extern "C" void SetCombatantOffBattlefield_02049f3c(unsigned char* combatant);

extern const short data_ov000_02182ff8[][3];
extern const signed char data_ov000_02182fd4[][3];

// USA: ReplaceEnemiesWithFormation_ov000_021620f0
extern "C" ARM void ReplaceEnemiesWithFormation_ov000_021620f0(Struct_ov000_021620f0_6* battleScene, int formationIndex) {
    unsigned short groupMonsterId;
    int enemySlot;
    Struct_ov000_021620f0_8* enemy;
    Struct_ov000_021620f0_4* encounter = &battleScene->pBattle_29c_->encounter_81b0_;
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    Struct_02070b6c_3* monsterBattleDataTable = (Struct_02070b6c_3*)battleScene->pBattleSetup_2a0_->monsterBattleDataTable_684_;
    Struct_0206f01c_2* monsterTable = (Struct_0206f01c_2*)battleScene->pBattleSetup_2a0_->monsterTable_678_;
    encounter->enemyCount_0_ = 0;
    encounter->aliveEnemyCount_1_0_ = 0;
    encounter->enemyGroupCount_1_4_ = 0;
    encounter->monsterKindCount_1_6_ = 0;
    encounter->leadMonsterId_2_ = 0;
    for (int i = 0; i < 3; i++) {
        memset(&encounter->enemyGroups_4_[i], 0, sizeof(Struct_ov000_021620f0_2));
    }
    for (int i = 0; i < 4; i++) {
        func_ov000_021620d8((Struct_ov000_02161e30_3*)&encounter->monsterKinds_4c_[i]);
    }
    const short* monsterIds = data_ov000_02182ff8[formationIndex];
    const signed char* enemyCounts = data_ov000_02182fd4[formationIndex];
    int groupIndex;
    for (groupIndex = 0, enemySlot = 0; monsterIds[groupIndex] != -1; groupIndex++) {
        Struct_02048934* monsterBattleData = FindMonsterBattleData_02070fd0(monsterBattleDataTable, monsterIds[groupIndex]);
        Struct_02048850_2* monsterData = FindMonsterData_0206f4f0(monsterTable, monsterIds[groupIndex]);
        if (!monsterBattleData || !monsterData) return;
        int monsterId = monsterIds[groupIndex];
        groupMonsterId = monsterId;
        encounter->enemyGroups_4_[groupIndex].monsterId_0_ = groupMonsterId;
        encounter->monsterKinds_4c_[groupIndex].monsterId_2_ = groupMonsterId;
        encounter->monsterKinds_4c_[groupIndex].nextNameSuffix_0_ = 1;
        encounter->enemyGroupCount_1_4_++;
        encounter->monsterKindCount_1_6_++;
        for (int i = 0; i < enemyCounts[groupIndex]; i++, enemySlot++) {
            enemy = (Struct_ov000_021620f0_8*)GetEnemyByIndex_0200fea4(gameState, enemySlot + 0xc0);
            Struct_ov000_021620f0_7* currentStats = &battleScene->pBattleSetup_2a0_->enemyCurrentStats_158_[enemySlot];
            InitModifiableCombatStats_020891cc(currentStats);
            if (!enemy) {
                func_ov000_02167c28((unsigned char*)battleScene, enemySlot + 0xc0);
                enemy = &battleScene->enemies_5e24_[enemySlot];
                InitEnemy_02048614((unsigned char*)enemy);
                SetCombatantBattleState_02049c88(enemy, &battleScene->enemyBattleStates_6aa4_[enemySlot]);
                InitEnemyCombatStats_02089630(currentStats, monsterBattleData->baseStats_2c_, 0);
                enemy->obj3D_0_.SetField06(battleScene->currentZoneID_ec8_);
                enemy->pCurrentStats_138_ = currentStats;
                enemy->pBaseStats_134_ = monsterBattleData->baseStats_2c_;
                enemy->pMonsterBattleData_148_ = monsterBattleData;
                SetEnemyMonsterData_02048850((Struct_02048850*)enemy, monsterData);
                enemy->obj3D_0_.MakeHidden();
                SetCombatantOffBattlefield_02049f3c((unsigned char*)enemy);
                SetGameObjectByIndex_0200fd38(gameState, enemySlot + 0xc0, (GameObject*)enemy);
            }
            func_02048934(enemy, monsterBattleData, battleScene->pBattle_29c_->inline_ov000_021620f0());
            unsigned short maxHP = enemy->maxHP_188_;
            unsigned short maxMP = enemy->maxMP_18a_;
            enemy->pCurrentStats_138_->currHP_0_ = maxHP;
            enemy->pCurrentStats_138_->maxHP_4_ = maxHP;
            enemy->pCurrentStats_138_->currMP_2_ = maxMP;
            enemy->pCurrentStats_138_->maxMP_6_ = maxMP;
            unsigned char nameSuffixIndex = func_ov000_02161bb8((unsigned char*)&encounter->monsterKinds_4c_[groupIndex]);
            if (nameSuffixIndex == 1) {
                nameSuffixIndex = 0;
            } else if (nameSuffixIndex == 2) {
                func_ov000_02161274((GameObject*)enemy);
            }
            enemy->obj3D_0_.unknown_2_ = monsterId;
            enemy->groupIndex_17c_ = groupIndex;
            enemy->pCurrentStats_138_->nameSuffixIndex_25_ = nameSuffixIndex;
            BuildEnemyName_020488ec((char*)enemy);
            enemy->nextMonsterId_186_ = groupMonsterId;
            enemy->nextGroupIndex_18c_ = groupIndex;
            enemy->nameSuffixIndex_18d_ = nameSuffixIndex;
            enemy->isNextMonsterPending_184_ = 1;
            int usedNameSuffixIndex = enemy->pCurrentStats_138_->inline_ov000_021620f0_2();
            encounter->monsterKinds_4c_[groupIndex].usedNameSuffixes_4_ |= 1 << usedNameSuffixIndex;
            func_ov000_02161bec((unsigned char*)&encounter->monsterKinds_4c_[groupIndex]);
            encounter->enemyGroups_4_[groupIndex].enemySlots_2_[i] = enemySlot;
            encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_++;
            encounter->enemyGroups_4_[groupIndex].aliveEnemyCount_a_4_++;
            encounter->enemyCount_0_++;
            encounter->aliveEnemyCount_1_0_++;
        }
    }
}
