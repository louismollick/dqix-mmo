#include <globaldefs.h>
#if defined(jpn)
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02070b6c_3;
struct Struct_0206f01c_2;
struct Struct_02010088;
struct Struct_02048934;
struct Random;
struct Struct_02048850;
struct Struct_02048850_2;
struct LocalWireless_0202c1a4;

extern "C" void* func_0202ae18(void);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void __clear(void* arg0, int arg1);
extern "C" unsigned char* FindMonsterBattleData_02070fd0(Struct_02070b6c_3* table, int monsterId);
extern "C" Struct_02048850_2* FindMonsterData_0206f4f0(Struct_0206f01c_2* monsterTable, int monsterId);
extern "C" int IsDead_02010088(Struct_02010088* object);
extern "C" int func_ov000_02161bb8(unsigned char* arg0);
extern "C" void func_02048934(void* arg0, Struct_02048934* arg1, Random* arg2);
extern "C" void InitModifiableCombatStats_020891cc(void* stats);
extern "C" void InitEnemyCombatStats_02089630(void* currentStats, void* baseStats, int isMaxHPFixed);
extern "C" void func_ov000_02161bec(unsigned char* arg0);
extern "C" void InitEnemy_02048614(unsigned char* enemy);
extern "C" void SetCombatantBattleState_02049c88(void* combatant, void* battleState);
extern "C" void SetEnemyMonsterData_02048850(Struct_02048850* enemy, Struct_02048850_2* monsterData);
extern "C" void BuildEnemyName_020488ec(char* enemy);
extern "C" void SetCombatantOffBattlefield_02049f3c(unsigned char* combatant);
extern "C" void SetGameObjectByIndex_0200fd38(GameState* gameState, int index, GameObject* object);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);

struct Struct_ov000_02161380 {
    unsigned short currHP_0_;
    unsigned short currMP_2_;
    unsigned short maxHP_4_;
    unsigned short maxMP_6_;
    unsigned char unknown_8_[0x10];
    unsigned int timedEffectFlags_18_;
    unsigned char unknown_1c_[9];
    unsigned char nameSuffixIndex_25_;
    unsigned char unknown_26_[0xa4 - 0x26];
};

struct Struct_ov000_02161380_2 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0x134 - 0xac];
    unsigned char* pBaseStats_134_;
    Struct_ov000_02161380* pCurrentStats_138_;
    unsigned char unknown_13c_[0xc];
    unsigned char* pMonsterBattleData_148_;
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

struct Struct_01ff8b48_3 { unsigned char unknown_0_[0x70]; };

struct Struct_ov000_02161380_3 {
    unsigned char unknown_0_[0x158];
    Struct_ov000_02161380 enemyCurrentStats_158_[8];
};

struct Struct_ov000_02161380_4 {
    unsigned short monsterId_0_;
    unsigned char enemySlots_2_[8];
    unsigned char enemyCount_a_0_ : 4;
    unsigned char aliveEnemyCount_a_4_ : 4;
    unsigned char unknown_b_[2];
    unsigned char replacedEnemySlots_d_[8];
    unsigned char replacedEnemyCount_15_;
    unsigned char unknown_16_[2];
};

struct Struct_ov000_02161380_5 {
    unsigned char nextNameSuffix_0_;
    unsigned char unknown_1_;
    unsigned short monsterId_2_;
    unsigned int usedNameSuffixes_4_;
};

struct Struct_ov000_02161380_6 {
    unsigned char unknown_0_0_ : 4;
    unsigned char enemyGroupCount_0_4_ : 2;
    unsigned char monsterKindCount_0_6_ : 2;
};

struct Struct_ov000_02161380_7 {
    unsigned char enemyCount_0_;
    unsigned char aliveEnemyCount_1_0_ : 4;
    unsigned char enemyGroupCount_1_4_ : 2;
    unsigned char monsterKindCount_1_6_ : 2;
    unsigned char unknown_2_[2];
    Struct_ov000_02161380_4 enemyGroups_4_[3];
    Struct_ov000_02161380_5 monsterKinds_4c_[4];
};

struct Struct_ov000_02161380_8 {
    unsigned char unknown_0_[0x81b0];
    Struct_ov000_02161380_7 encounter_81b0_;
};

struct Struct_ov000_02161380_9 {
    Object3D obj3D_0_;
};

struct Struct_ov000_02161380_10 {
    unsigned char unknown_0_[LOW_REGION(0x218,0x29c)];
    Struct_ov000_02161380_8* pBattle_29c_;
    Struct_ov000_02161380_3* pBattleSetup_2a0_;
    unsigned char unknown_2a4_[0xc14];
    Struct_ov000_02161380_9* pEnemyModels_eb8_[4];
    unsigned short currentZoneID_ec8_;
    unsigned char unknown_eca_[LOW_REGION(0x51ce,0x4f5a)];
    Struct_ov000_02161380_2 enemies_5e24_[8];
    Struct_01ff8b48_3 enemyBattleStates_6aa4_[8];
};

// USA: SummonEnemy_ov000_02161380
extern "C" ARM int SummonEnemy_ov000_02161380(Struct_ov000_02161380_10* battleScene, int monsterId, int groupIndex, int arg3) {
    Struct_02070b6c_3* monsterBattleDataTable;
    GameState* gameState;
    void* wireless;
    Struct_0206f01c_2* monsterTable;
    int combatantIndex;
    Struct_02048850_2* monsterData;
    int reusePass;
    Struct_ov000_02161380* newEnemyStats;
    int previousNameSuffixIndex;
    unsigned short reusedMaxHP;
    Struct_ov000_02161380* reusedEnemyStats;
    int newNameSuffixIndex;
    unsigned char* monsterBattleData;
    Struct_ov000_02161380_2* reusedEnemy;
    int replacedSlotIndex;
    Struct_ov000_02161380_2* newEnemy;
    Struct_ov000_02161380_7* encounter;
    encounter = &battleScene->pBattle_29c_->encounter_81b0_;
    int aliveEnemyLimit = 5;
    if (monsterId == 0x10a) aliveEnemyLimit = 8;
    if (aliveEnemyLimit <= encounter->aliveEnemyCount_1_0_) return -1;

    Struct_ov000_02161380_9* enemyModel = 0;
    for (int i = 0; i < 4; i++) {
        Struct_ov000_02161380_9* candidateModel = battleScene->pEnemyModels_eb8_[i];
        if (candidateModel && monsterId == candidateModel->obj3D_0_.unknown_2_) {
            enemyModel = candidateModel;
            break;
        }
    }
    if (!enemyModel) return -1;

    gameState = GameState::GetInstance();
    wireless = func_0202ae18();
    monsterBattleDataTable = (Struct_02070b6c_3*)((unsigned char*)battleScene->pBattleSetup_2a0_ + 0x684);
    monsterTable = (Struct_0206f01c_2*)((unsigned char*)battleScene->pBattleSetup_2a0_ + 0x678);
    combatantIndex = -1;
    for (int i = 0; i < 8; i++) {
        if (GetEnemyByIndex_0200fea4(gameState, i + 0xc0) == 0) {
            combatantIndex = (short)(i + 0xc0);
            break;
        }
    }

    int isGroupFound = 0;
    int monsterKindIndex = -1;
    if (groupIndex < 0) {
        for (int i = 0; i < encounter->enemyGroupCount_1_4_; i++) {
            if (monsterId == encounter->enemyGroups_4_[i].monsterId_0_) {
                groupIndex = i;
                isGroupFound = 1;
                break;
            }
        }
    } else {
        isGroupFound = 1;
    }

    if (!isGroupFound) {
        if (encounter->enemyGroupCount_1_4_ >= 3) {
            int replacedGroupIndex;
            for (replacedGroupIndex = 0; replacedGroupIndex < ((Struct_ov000_02161380_6*)((unsigned char*)encounter + 1))->enemyGroupCount_0_4_; replacedGroupIndex++) {
                if (encounter->enemyGroups_4_[replacedGroupIndex].aliveEnemyCount_a_4_ == 0) {
                    groupIndex = replacedGroupIndex;
                    break;
                }
            }
            if (replacedGroupIndex >= 3) return -1;
            for (int i = 0; i < encounter->monsterKindCount_1_6_; i++) {
                if (monsterId == encounter->monsterKinds_4c_[i].monsterId_2_) {
                    monsterKindIndex = i;
                    break;
                }
            }
            if (monsterKindIndex <= -1) {
                unsigned int monsterKindCount = ((Struct_ov000_02161380_6*)((unsigned char*)encounter + 1))->monsterKindCount_0_6_;
                if (monsterKindCount >= 4) return -1;
                monsterKindIndex = monsterKindCount;
                encounter->monsterKindCount_1_6_ = monsterKindIndex + 1;
                memset(&encounter->monsterKinds_4c_[monsterKindIndex], 0, sizeof(Struct_ov000_02161380_5));
                encounter->monsterKinds_4c_[monsterKindIndex].monsterId_2_ = monsterId;
                encounter->monsterKinds_4c_[monsterKindIndex].nextNameSuffix_0_ = 1;
            }
            replacedSlotIndex = 0;
            if (combatantIndex < 0) {
                combatantIndex = (short)(encounter->enemyGroups_4_[groupIndex].enemySlots_2_[0] + 0xc0);
                replacedSlotIndex = 1;
            }
            unsigned char replacedEnemySlots[8];
            __clear(replacedEnemySlots, 8);
            unsigned char replacedEnemyCount = 0;
            for (; replacedSlotIndex < encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_; replacedSlotIndex++) {
                replacedEnemySlots[replacedEnemyCount++] = encounter->enemyGroups_4_[groupIndex].enemySlots_2_[replacedSlotIndex];
            }
            memset(&encounter->enemyGroups_4_[groupIndex], 0, sizeof(Struct_ov000_02161380_4));
            encounter->enemyGroups_4_[groupIndex].monsterId_0_ = monsterId;
            memcpy(encounter->enemyGroups_4_[groupIndex].replacedEnemySlots_d_, replacedEnemySlots, 8);
            encounter->enemyGroups_4_[groupIndex].replacedEnemyCount_15_ = replacedEnemyCount;
        } else {
            groupIndex = encounter->enemyGroupCount_1_4_;
            monsterKindIndex = encounter->monsterKindCount_1_6_;
            encounter->enemyGroupCount_1_4_ = groupIndex + 1;
            encounter->monsterKindCount_1_6_++;
            memset(&encounter->enemyGroups_4_[groupIndex], 0, sizeof(Struct_ov000_02161380_4));
            memset(&encounter->monsterKinds_4c_[monsterKindIndex], 0, sizeof(Struct_ov000_02161380_5));
            unsigned short newGroupMonsterId = monsterId;
            encounter->enemyGroups_4_[groupIndex].monsterId_0_ = newGroupMonsterId;
            encounter->monsterKinds_4c_[monsterKindIndex].monsterId_2_ = newGroupMonsterId;
            encounter->monsterKinds_4c_[monsterKindIndex].nextNameSuffix_0_ = 1;
        }
    } else {
        for (int i = 0; i < encounter->monsterKindCount_1_6_; i++) {
            if (encounter->monsterKinds_4c_[i].monsterId_2_ == encounter->enemyGroups_4_[groupIndex].monsterId_0_) {
                monsterKindIndex = i;
                break;
            }
        }
    }

    monsterBattleData = FindMonsterBattleData_02070fd0(monsterBattleDataTable, monsterId);
    monsterData = FindMonsterData_0206f4f0(monsterTable, (short)monsterId);
    if (!monsterBattleData) return -1;
    if (!monsterData) return -1;

    for (reusePass = 0; reusePass < 2; reusePass++) {
        for (int i = 0; i < encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_; i++) {
            reusedEnemy = (Struct_ov000_02161380_2*)GetEnemyByIndex_0200fea4(gameState, encounter->enemyGroups_4_[groupIndex].enemySlots_2_[i] + 0xc0);
            if (!reusedEnemy) continue;
            unsigned char reusableStates[2];
            reusableStates[0] = (reusedEnemy->pCurrentStats_138_->timedEffectFlags_18_ & 0x2000) != 0;
            reusableStates[1] = IsDead_02010088((Struct_02010088*)reusedEnemy);
            if (reusableStates[reusePass] == 0) continue;
            if (reusedEnemy->isNextMonsterPending_184_ != 0) continue;

            encounter->enemyGroups_4_[groupIndex].aliveEnemyCount_a_4_++;
            encounter->aliveEnemyCount_1_0_++;
            previousNameSuffixIndex = reusedEnemy->pCurrentStats_138_->nameSuffixIndex_25_;
            newNameSuffixIndex = func_ov000_02161bb8((unsigned char*)&encounter->monsterKinds_4c_[monsterKindIndex]);
            func_02048934(reusedEnemy, (Struct_02048934*)monsterBattleData, (Random*)battleScene->pBattle_29c_);
            reusedMaxHP = reusedEnemy->maxHP_188_;
            unsigned short reusedMaxMP = reusedEnemy->maxMP_18a_;
            reusedEnemyStats = reusedEnemy->pCurrentStats_138_;
            InitModifiableCombatStats_020891cc(reusedEnemyStats);
            InitEnemyCombatStats_02089630(reusedEnemyStats, monsterBattleData + 0x2c, 0);
            reusedEnemy->pCurrentStats_138_->currHP_0_ = reusedMaxHP;
            reusedEnemy->pCurrentStats_138_->maxHP_4_ = reusedMaxHP;
            reusedEnemy->pCurrentStats_138_->currMP_2_ = reusedMaxMP;
            reusedEnemy->pCurrentStats_138_->maxMP_6_ = reusedMaxMP;
            reusedEnemy->nextMonsterId_186_ = monsterId;
            reusedEnemy->nextGroupIndex_18c_ = groupIndex;
            reusedEnemy->nameSuffixIndex_18d_ = newNameSuffixIndex;
            reusedEnemy->isNextMonsterPending_184_ = 1;
            encounter->monsterKinds_4c_[monsterKindIndex].usedNameSuffixes_4_ |= 1 << reusedEnemy->nameSuffixIndex_18d_;
            func_ov000_02161bec((unsigned char*)&encounter->monsterKinds_4c_[monsterKindIndex]);
            encounter->monsterKinds_4c_[monsterKindIndex].usedNameSuffixes_4_ &= ~(1 << previousNameSuffixIndex);
            return (short)(encounter->enemyGroups_4_[groupIndex].enemySlots_2_[i] + 0xc0);
        }
    }

    if (combatantIndex >= 0xc0) {
        int enemySlot = combatantIndex - 0xc0;
        newEnemyStats = &battleScene->pBattleSetup_2a0_->enemyCurrentStats_158_[enemySlot];
        newEnemy = &battleScene->enemies_5e24_[enemySlot];
        InitModifiableCombatStats_020891cc(newEnemyStats);
        if (newEnemy) {
            InitEnemy_02048614((unsigned char*)newEnemy);
            SetCombatantBattleState_02049c88(newEnemy, &battleScene->enemyBattleStates_6aa4_[enemySlot]);
            InitEnemyCombatStats_02089630(newEnemyStats, monsterBattleData + 0x2c, 0);
            newEnemy->obj3D_0_.SetField06(battleScene->currentZoneID_ec8_);
            newEnemy->pCurrentStats_138_ = newEnemyStats;
            newEnemy->pBaseStats_134_ = monsterBattleData + 0x2c;
            newEnemy->pMonsterBattleData_148_ = monsterBattleData;
            SetEnemyMonsterData_02048850((Struct_02048850*)newEnemy, monsterData);
            func_02048934(newEnemy, (Struct_02048934*)monsterBattleData, (Random*)battleScene->pBattle_29c_);
            unsigned short maxHP = newEnemy->maxHP_188_;
            unsigned short maxMP = newEnemy->maxMP_18a_;
            newEnemy->pCurrentStats_138_->currHP_0_ = maxHP;
            newEnemy->pCurrentStats_138_->maxHP_4_ = maxHP;
            newEnemy->pCurrentStats_138_->currMP_2_ = maxMP;
            newEnemy->pCurrentStats_138_->maxMP_6_ = maxMP;
            unsigned char* monsterKind = (unsigned char*)&encounter->monsterKinds_4c_[monsterKindIndex];
            unsigned char nameSuffixIndex = func_ov000_02161bb8(monsterKind);
            if (nameSuffixIndex == 1) nameSuffixIndex = 0;
            newEnemy->obj3D_0_.unknown_2_ = monsterId;
            newEnemy->groupIndex_17c_ = groupIndex;
            newEnemy->pCurrentStats_138_->nameSuffixIndex_25_ = nameSuffixIndex;
            BuildEnemyName_020488ec((char*)newEnemy);
            newEnemy->nextMonsterId_186_ = monsterId;
            newEnemy->nextGroupIndex_18c_ = groupIndex;
            newEnemy->nameSuffixIndex_18d_ = nameSuffixIndex;
            newEnemy->isNextMonsterPending_184_ = 1;
            newEnemy->obj3D_0_.MakeHidden();
            SetCombatantOffBattlefield_02049f3c((unsigned char*)newEnemy);
            encounter->monsterKinds_4c_[monsterKindIndex].usedNameSuffixes_4_ |= 1 << newEnemy->nameSuffixIndex_18d_;
            func_ov000_02161bec(monsterKind);
            SetGameObjectByIndex_0200fd38(gameState, combatantIndex, (GameObject*)newEnemy);
            encounter->enemyGroups_4_[groupIndex].enemySlots_2_[encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_] = enemySlot;
            encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_++;
            encounter->enemyGroups_4_[groupIndex].aliveEnemyCount_a_4_++;
            encounter->enemyCount_0_++;
            encounter->aliveEnemyCount_1_0_++;
            if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
                GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless);
            }
            return combatantIndex;
        }
    }
    return -1;
}
