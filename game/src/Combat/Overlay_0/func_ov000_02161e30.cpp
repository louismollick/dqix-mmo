#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02070b6c_3;
struct Struct_0206f01c_2;
struct Struct_02048850_2;
struct Struct_02048850;
struct Struct_02048934 { char unknown_0_[0x2c]; char baseStats_2c_[1]; };
struct Struct_ov000_02161e30_3 {
    unsigned char nextNameSuffix_0_;
    char unknown_1_;
    unsigned short monsterId_2_;
    unsigned int usedNameSuffixes_4_;
};
struct Struct_ov000_02161e30_4 {
    unsigned short monsterId_0_;
    unsigned char isQueued_2_;
    char unknown_3_[7];
    unsigned char enemyCount_a_0_ : 4;
    unsigned char aliveEnemyCount_a_4_ : 4;
    char unknown_b_[0xd];
};
struct Struct_0208ab34_3 {
    unsigned char unknown_0_;
    unsigned char aliveEnemyCount_1_0_ : 4;
    unsigned char unknown_1_4_ : 2;
    unsigned char monsterKindCount_1_6_ : 2;
    char unknown_2_[2];
    Struct_ov000_02161e30_4 enemyGroups_4_[3];
    Struct_ov000_02161e30_3 monsterKinds_4c_[3];
};
struct Struct_ov000_02161e30_5 {
    Random random_0_;
    char unknown_20_[0x81b0 - sizeof(Random)];
    Struct_0208ab34_3 encounter_81b0_;
};
struct Struct_ov000_02161e30_6 {
    char unknown_0_[0x678];
    char monsterTable_678_[0xc];
    char monsterBattleDataTable_684_[0xc];
};
struct Struct_ov000_02161e30 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    Struct_ov000_02161e30_5* pBattle_29c_;
    Struct_ov000_02161e30_6* pBattleSetup_2a0_;
};
struct Struct_ov000_02161e30_2 {
    unsigned short currHP_0_, currMP_2_, maxHP_4_, maxMP_6_;
    char unknown_8_[0x1d];
    unsigned char unknown_25_;
};
struct Struct_ov000_0215ab88 {
    char unknown_0_[0x138];
    Struct_ov000_02161e30_2* pCurrentStats_138_;
    char unknown_13c_[0xc];
    Struct_02048934* pMonsterBattleData_148_;
    char unknown_14c_[0x30];
    unsigned char groupIndex_17c_;
    char unknown_17d_[7];
    unsigned char isNextMonsterPending_184_;
    char unknown_185_;
    unsigned short nextMonsterId_186_;
    unsigned short maxHP_188_, maxMP_18a_;
    unsigned char nextGroupIndex_18c_, nameSuffixIndex_18d_;
};
extern "C" int* func_0202ae18();
extern "C" Struct_02048934* FindMonsterBattleData_02070fd0(Struct_02070b6c_3*, int);
extern "C" Struct_02048850_2* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" Struct_ov000_0215ab88* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void func_ov000_021620d8(Struct_ov000_02161e30_3*);
extern "C" void func_ov000_02167c28(unsigned char*, int);
extern "C" void InitModifiableCombatStats_020891cc(Struct_ov000_02161e30_2*);
extern "C" void InitEnemyCombatStats_02089630(Struct_ov000_02161e30_2*, void*, int);
extern "C" void SetEnemyMonsterData_02048850(Struct_02048850*, Struct_02048850_2*);
extern "C" void func_02048934(void*, Struct_02048934*, Random*);
extern "C" int func_ov000_02161bb8(Struct_ov000_02161e30_3*);
extern "C" void func_ov000_02161bec(unsigned char*);
static inline void* inline_ov000_02161e30(Struct_02048934* arg0) { return arg0->baseStats_2c_; }
static inline int inline_ov000_02161e30_2(Struct_0208ab34_3* arg0) { SDK_NULL_ASSERT(arg0); return arg0->monsterKindCount_1_6_; }

static inline unsigned char inline_ov000_02161e30_3(Struct_ov000_0215ab88* arg0) { SDK_NULL_ASSERT(arg0); return arg0->pCurrentStats_138_->unknown_25_; }

// USA: MergeEnemyGroup_ov000_02161e30
extern "C" ARM void MergeEnemyGroup_ov000_02161e30(Struct_ov000_02161e30* battleScene, int combatantIndex, int monsterId) {
    Struct_02048934* monsterBattleData;
    Struct_ov000_0215ab88* enemy;
    Struct_0208ab34_3* const encounter = &battleScene->pBattle_29c_->encounter_81b0_;
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    Struct_ov000_02161e30_6* battleSetup = battleScene->pBattleSetup_2a0_;
    Struct_0206f01c_2* monsterTable = (Struct_0206f01c_2*)battleScene->pBattleSetup_2a0_->monsterTable_678_;
    monsterBattleData = FindMonsterBattleData_02070fd0((Struct_02070b6c_3*)battleSetup->monsterBattleDataTable_684_, monsterId);
    Struct_02048850_2* monsterData = FindMonsterData_0206f4f0(monsterTable, (short)monsterId);
    if (!monsterBattleData || !monsterData) return;
    enemy = GetEnemyByIndex_0200fea4(gameState, combatantIndex);
    int groupIndex = enemy->groupIndex_17c_;
    encounter->unknown_0_ -= encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_ - 1;
    encounter->aliveEnemyCount_1_0_ -= encounter->enemyGroups_4_[groupIndex].aliveEnemyCount_a_4_ - 1;
    memset(&encounter->enemyGroups_4_[groupIndex], 0, sizeof(Struct_ov000_02161e30_4));
    encounter->enemyGroups_4_[groupIndex].aliveEnemyCount_a_4_ = 1;
    encounter->enemyGroups_4_[groupIndex].enemyCount_a_0_ = 1;
    encounter->enemyGroups_4_[groupIndex].monsterId_0_ = monsterId;
    encounter->enemyGroups_4_[groupIndex].isQueued_2_ = combatantIndex - 0xc0;
    int isMonsterKindFound = 0;
    int monsterKindIndex = 0;
    for (int i = 0; i < encounter->monsterKindCount_1_6_; i++) {
        if (monsterId == encounter->monsterKinds_4c_[i].monsterId_2_) {
            monsterKindIndex = i;
            isMonsterKindFound = 1;
            break;
        }
    }
    if (!isMonsterKindFound) {
        monsterKindIndex = inline_ov000_02161e30_2(encounter);
        encounter->monsterKindCount_1_6_ = monsterKindIndex + 1;
        func_ov000_021620d8(&encounter->monsterKinds_4c_[monsterKindIndex]);
        encounter->monsterKinds_4c_[monsterKindIndex].monsterId_2_ = monsterId;
        encounter->monsterKinds_4c_[monsterKindIndex].nextNameSuffix_0_ = 1;
    }
    func_ov000_02167c28((unsigned char*)battleScene, combatantIndex);
    Struct_ov000_02161e30_2* currentStats = enemy->pCurrentStats_138_;
    InitModifiableCombatStats_020891cc(currentStats);
    InitEnemyCombatStats_02089630(currentStats, inline_ov000_02161e30(monsterBattleData), 0);
    enemy->pMonsterBattleData_148_ = monsterBattleData;
    int height = ((Object3D*)enemy)->GetHeight();
    int radius = ((Object3D*)enemy)->GetRadius();
    SetEnemyMonsterData_02048850((Struct_02048850*)enemy, monsterData);
    ((Object3D*)enemy)->SetHeight(height);
    ((Object3D*)enemy)->SetRadius(radius);
    func_02048934(enemy, monsterBattleData, &battleScene->pBattle_29c_->random_0_);
    unsigned short maxHP = enemy->maxHP_188_;
    unsigned short maxMP = enemy->maxMP_18a_;
    enemy->pCurrentStats_138_->currHP_0_ = maxHP;
    enemy->pCurrentStats_138_->maxHP_4_ = maxHP;
    enemy->pCurrentStats_138_->currMP_2_ = maxMP;
    enemy->pCurrentStats_138_->maxMP_6_ = maxMP;
    Struct_ov000_02161e30_3* monsterKind = &encounter->monsterKinds_4c_[monsterKindIndex];
    unsigned char nameSuffixIndex = func_ov000_02161bb8(monsterKind);
    enemy->nextMonsterId_186_ = monsterId;
    if (nameSuffixIndex == 1) nameSuffixIndex = 0;
    enemy->nextGroupIndex_18c_ = groupIndex;
    enemy->nameSuffixIndex_18d_ = nameSuffixIndex;
    enemy->isNextMonsterPending_184_ = 1;
    int usedNameSuffixIndex = inline_ov000_02161e30_3(enemy);
    encounter->monsterKinds_4c_[monsterKindIndex].usedNameSuffixes_4_ |= 1 << usedNameSuffixIndex;
    func_ov000_02161bec(&monsterKind->nextNameSuffix_0_);
}
