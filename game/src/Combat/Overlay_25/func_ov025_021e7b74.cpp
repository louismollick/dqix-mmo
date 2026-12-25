#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include <std_library_functions.h>

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_02070f98_2;
struct Struct_02070fe4;
struct Struct_02070f98 { unsigned short monsterId_0_0_ : 15; unsigned short unknown_1_7_ : 1; };
struct Struct_ov025_021e7b74 { char unknown_0_[0x400]; unsigned int monsterBattleDataTable_400_[3]; };
struct Struct_ov025_021e7b74_2 { char unknown_0_[0x284]; Struct_ov025_021e7b74 unknown_284_; };
struct Struct_ov001_02158ae4_3 { char unknown_0_[0x240]; Vector3i lineupEye_240_; };
struct Struct_02033834;
extern "C" Struct_ov025_021e7b74_2* func_ov017_021b8478(void*);
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void*, short*, int, int);
extern "C" int func_ov000_0215ed34(void*, short*, int);
extern "C" int func_ov000_02167484(short*, int);
extern "C" int GetMonsterBattleDataCount_02070fe4(Struct_02070fe4*);
extern "C" Struct_02070f98* GetMonsterBattleDataByIndex_02070f98(Struct_02070f98_2*, int);
extern "C" void ReloadBattleMonsters_ov025_021e771c(short*, int, short*, int);
extern "C" void RebuildEnemyAsNextMonster_ov000_02161c0c(void*, int);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);
extern "C" void ArrangeEnemyLineup_ov000_021677fc(void*);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char*);
extern "C" Struct_ov001_02158ae4_3* GetBattleCamera_ov000_02160f14(void*);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" unsigned char* GetCombatantSlots_ov000_02163524(void*);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" int GetCombatantCell_020493a4(unsigned char*);
extern "C" void func_ov000_02167fb0(void*, GameObject*);
extern "C" void ClearCombatantEffectSlot_020d7334(unsigned char*, int);

// USA: RunBACTReloadEnemiesCommand_ov025_021e7b74
extern "C" ARM int RunBACTReloadEnemiesCommand_ov025_021e7b74(void*, void*, void*, void* battle) {
    int enemyCount;
    Struct_ov025_021e7b74* battleDataTableView;
    GameResources* gameResources = GetGameResources();
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021e7b74_2* battleSetup = func_ov017_021b8478(gameResources->unknown_ptr_3718);
    void* battleScene = GetBattleScene_ov000_02160130();
    short enemyIndices[8];
    enemyCount = (unsigned char)CollectEnemyCombatantIndices_ov000_0215eb1c(battle, enemyIndices, 8, 0x10);
    short monsterIds[12];
    unsigned char modelMonsterCount = func_ov000_0215ed34(battle, monsterIds, 12);
    unsigned char monsterIdCount = func_ov000_02167484(monsterIds, modelMonsterCount);
    battleDataTableView = &battleSetup->unknown_284_;
    int battleDataCount = GetMonsterBattleDataCount_02070fe4((Struct_02070fe4*)battleDataTableView->monsterBattleDataTable_400_);
    for (int i = 0; i < battleDataCount; ++i) {
        Struct_02070f98* battleData = GetMonsterBattleDataByIndex_02070f98((Struct_02070f98_2*)battleDataTableView->monsterBattleDataTable_400_, i);
        if (!battleData) continue;
        int isNewMonsterId = 1;
        short* knownMonsterId = monsterIds;
        for (int j = 0; j < monsterIdCount; ++j, ++knownMonsterId) {
            if (battleData->monsterId_0_0_ == *knownMonsterId) { isNewMonsterId = 0; break; }
        }
        if (isNewMonsterId) monsterIds[monsterIdCount++] = battleData->monsterId_0_0_;
    }
    ReloadBattleMonsters_ov025_021e771c(monsterIds, modelMonsterCount, monsterIds, monsterIdCount);
    unsigned char isEnemyPresent[8];
    memset(isEnemyPresent, 0, sizeof(isEnemyPresent));
    short* reloadedEnemyIndex = enemyIndices;
    for (int i = 0; i < enemyCount; ++i) {
        int enemyIndex = *reloadedEnemyIndex;
        reloadedEnemyIndex++;
        isEnemyPresent[enemyIndex - 0xc0] = 1;
        RebuildEnemyAsNextMonster_ov000_02161c0c(battleScene, enemyIndex);
    }
    unsigned char* enemyPresentFlag = isEnemyPresent;
    for (short clearedIndex = 0xc0; clearedIndex <= 0xc7; ++clearedIndex, ++enemyPresentFlag) {
        if (!*enemyPresentFlag) ClearGameObjectByIndex_0200fd48(gameState, clearedIndex);
    }
    ArrangeEnemyLineup_ov000_021677fc(battleScene);
    MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
    Vector3i lineupEye = GetBattleCamera_ov000_02160f14(battleScene)->lineupEye_240_;
    int eyeZ = lineupEye.z;
    for (int turnedIndex = 0xc0; turnedIndex < 0xc8; ++turnedIndex) {
        GameObject* enemy = gameState->GetCombatantByIndex(turnedIndex);
        if (!enemy) continue;
        Vector3i facedPoint = {};
        facedPoint.z = eyeZ;
        Vector3i enemyPosition = enemy->obj3D_.position_;
        enemyPosition.y = 0;
        Vector3i direction;
        Vector3fix_Subtract(&facedPoint, &enemyPosition, &direction);
        direction.y = 0;
        Vector3fix_Normalize(&direction, &direction);
        SetFacingInstantly_02033874((Struct_02033834*)enemy, fix32_Atan2(direction.x, direction.z));
    }
    unsigned char* combatantSlots = GetCombatantSlots_ov000_02163524(battleScene);
    short* placedEnemyIndex = enemyIndices;
    for (int i = 0; i < enemyCount; ++placedEnemyIndex, ++i) {
        GameObject* placedEnemy = GetEnemyByIndex_0200fea4(gameState, *placedEnemyIndex);
        if (placedEnemy && GetCombatantCell_020493a4((unsigned char*)placedEnemy) == 0xff) {
            func_ov000_02167fb0(battleScene, placedEnemy);
            ClearCombatantEffectSlot_020d7334(combatantSlots, *placedEnemyIndex);
        }
    }
    return 1;
}
