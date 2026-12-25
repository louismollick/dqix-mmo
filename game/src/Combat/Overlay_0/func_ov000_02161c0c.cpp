#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov000_02161c0c_3;
struct Struct_02070b6c_3;
struct Struct_0206f01c_2;
struct Struct_02048850;
struct Struct_02048850_2;
struct Struct_02010604;

extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void func_ov000_02167c28(unsigned char* arg0, int arg1);
extern "C" unsigned char* FindMonsterBattleData_02070fd0(struct Struct_02070b6c_3* table, int monsterId);
extern "C" struct Struct_02048850_2* FindMonsterData_0206f4f0(struct Struct_0206f01c_2* monsterTable, int monsterId);
extern "C" void InitEnemy_02048614(unsigned char* enemy);
extern "C" void SetCombatantBattleState_02049c88(unsigned char* combatant, int battleState);
extern "C" void SetEnemyMonsterData_02048850(struct Struct_02048850* enemy, struct Struct_02048850_2* monsterData);
extern "C" void CloneEnemyObject_02048588(unsigned char* sourceObject, unsigned char* clone);
extern "C" void SetMotion_02033b88(struct Struct_02010604* object, int motion);
extern "C" void func_ov000_02161dfc(unsigned char* arg0, unsigned char* arg1);
extern "C" void BuildEnemyName_020488ec(char* enemy);
extern "C" void func_ov000_02161274(GameObject* arg0);
extern "C" void StageEnemyTexturePalette_ov000_02166784(struct Struct_ov000_02161c0c_3* battleScene, unsigned char* enemyModel, unsigned char* enemy);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);

struct Struct_ov000_02161c0c {
    char unknown_0_[2];
    short monsterId_2_;
};

struct Struct_ov000_02161c0c_2 {
    char unknown_0_[0x11];
    signed char replacedEnemySlots_11_[8];
    unsigned char replacedEnemyCount_19_;
};

#if defined(jpn)
enum { Enum_ov000_02161c0c_672 = 0x21c, Enum_ov000_02161c0c_3768 = 0xe34, Enum_ov000_02161c0c_3784 = 0xe44, Enum_ov000_02161c0c_668 = 0x218 };
#else
enum { Enum_ov000_02161c0c_672 = 0x2a0, Enum_ov000_02161c0c_3768 = 0xeb8, Enum_ov000_02161c0c_3784 = 0xec8, Enum_ov000_02161c0c_668 = 0x29c };
#endif

// USA: RebuildEnemyAsNextMonster_ov000_02161c0c
extern "C" ARM void RebuildEnemyAsNextMonster_ov000_02161c0c(unsigned char* battleScene, int combatantIndex) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* enemy = (unsigned char*)GetEnemyByIndex_0200fea4(gameState, combatantIndex);
    unsigned char* battleSetupBytes = *(unsigned char**)(battleScene + Enum_ov000_02161c0c_672);
    struct Struct_02070b6c_3* monsterBattleDataTable = (struct Struct_02070b6c_3*)(battleSetupBytes + 0x684);
    struct Struct_0206f01c_2* monsterTable = (struct Struct_0206f01c_2*)(battleSetupBytes + 0x678);
    struct Struct_ov000_02161c0c* enemyModel = 0;
    unsigned short nextMonsterId = *(unsigned short*)(enemy + 0x186);
    for (int i = 0; i < 4; i++) {
        struct Struct_ov000_02161c0c* candidateModel = *(struct Struct_ov000_02161c0c**)(battleScene + i * 4 + Enum_ov000_02161c0c_3768);
        if (candidateModel == 0) continue;
        if (nextMonsterId == candidateModel->monsterId_2_) {
            enemyModel = candidateModel;
            break;
        }
    }
    if (enemyModel == 0) return;

    func_ov000_02167c28(battleScene, combatantIndex);
    unsigned short monsterId = *(unsigned short*)(enemy + 0x186);
    unsigned char groupIndex = enemy[0x18c];
    unsigned char nameSuffixIndex = enemy[0x18d];
    int battleState = *(int*)(enemy + 0x13c);
    unsigned char* monsterBattleData = FindMonsterBattleData_02070fd0(monsterBattleDataTable, monsterId);
    struct Struct_02048850_2* monsterData = FindMonsterData_0206f4f0(monsterTable, (short)monsterId);
    unsigned char* currentStats = *(unsigned char**)(battleScene + Enum_ov000_02161c0c_672) + 0x158 + (combatantIndex - 0xc0) * 0xa4;

    InitEnemy_02048614(enemy);
    *(short*)(enemy + 4) = combatantIndex;
    SetCombatantBattleState_02049c88(enemy, battleState);
    *(unsigned char**)(enemy + 0x148) = monsterBattleData;
    SetEnemyMonsterData_02048850((struct Struct_02048850*)enemy, monsterData);
    CloneEnemyObject_02048588((unsigned char*)enemyModel, enemy);
    ((Object3D*)enemy)->SetField06(*(unsigned short*)(battleScene + Enum_ov000_02161c0c_3784));
    enemy[0x17c] = groupIndex;
    SetMotion_02033b88((struct Struct_02010604*)enemy, 0);
    *(unsigned char**)(enemy + 0x138) = currentStats;
    func_ov000_02161dfc(currentStats, monsterBattleData + 0x6c);
    (*(unsigned char**)(enemy + 0x138))[0x25] = nameSuffixIndex;
    BuildEnemyName_020488ec((char*)enemy);
    enemy[0xc2] |= 0x20;
    enemy[0x18d] = nameSuffixIndex;
    if (nameSuffixIndex == 2) {
        func_ov000_02161274((GameObject*)enemy);
    }
    StageEnemyTexturePalette_ov000_02166784((struct Struct_ov000_02161c0c_3*)battleScene, (unsigned char*)enemyModel, enemy);

    int clearedGroupIndex = groupIndex;
    battleScene = *(unsigned char**)(battleScene + Enum_ov000_02161c0c_668) + 0x81b0;
    for (combatantIndex = 0; combatantIndex < ((struct Struct_ov000_02161c0c_2*)(battleScene + clearedGroupIndex * 0x18))->replacedEnemyCount_19_; combatantIndex++) {
        ClearGameObjectByIndex_0200fd48(gameState, (short)(((struct Struct_ov000_02161c0c_2*)(battleScene + clearedGroupIndex * 0x18))->replacedEnemySlots_11_[combatantIndex] + 0xc0));
    }
    memset(battleScene + 0x11 + groupIndex * 0x18, 0, 8);
    (battleScene + groupIndex * 0x18)[0x19] = 0;
}
