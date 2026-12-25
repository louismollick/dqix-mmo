#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_ov025_021e7890_3 {
#if defined(jpn)
    char unknown_0_[0x508];
#else
    char unknown1_0_[0x718];
#endif
    void* pBattleManager_718_;
};
struct Struct_ov025_021e7890_4 {
    char unknown_0_[0x3000];
    Struct_ov025_021e7890_3 unknown_3000_;
};

struct Struct_02070fe4 {
    unsigned int unknown_0_0_ : 12;
};
struct Struct_02070f98 {
    unsigned short monsterId_0_0_ : 15;
    unsigned short unknown_1_7_ : 1;
};
struct Struct_02070f98_2 {
    Struct_02070fe4 header_0_;
    struct Struct_02070f98* unknown_4_;
};
struct Struct_ov025_021e7890_5 {
    char unknown_0_[0x400];
    Struct_02070f98_2 monsterBattleDataTable_400_;
};
struct Struct_ov025_021e7890_6 {
    char unknown_0_[0x284];
    Struct_ov025_021e7890_5 unknown_284_;
};

struct Struct_ov025_021e7890_7 {
    unsigned int unknown_0_[0x70 / 4];
};
struct Struct_ov025_021e7890_8 {
    char unknown_0_[0x10];
    float cellPosition_10_[3];
    unsigned char cell_1c_;
    unsigned char destinationCell_1d_;
    unsigned char reservedCell_1e_;
    unsigned char targetCell_1f_;
    int flags_20_;
    char unknown_24_[0x4c - 0x24];
    unsigned char targetIndex_4c_;
    unsigned char nearestOpponentIndex_4d_;
    char unknown_4e_[0x70 - 0x4e];
};
struct Struct_ov025_021e7890 {
    char unknown_0_[0x13c];
    Struct_ov025_021e7890_8* pBattleState_13c_;
};

struct BattleAction_ov000_0215440c_2;
struct Struct_ov000_0215440c_4 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};
struct Struct_ov025_021e7890_2 {
    unsigned short actionId_0_;
};

extern "C" Struct_ov025_021e7890_6* func_ov017_021b8478(void* arg0);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" Struct_ov000_0215440c_4* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" int GetMonsterBattleDataCount_02070fe4(Struct_02070fe4* table);
extern "C" Struct_02070f98* GetMonsterBattleDataByIndex_02070f98(Struct_02070f98_2* table, int index);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int ReloadBattleMonsters_ov025_021e771c(short* modelMonsterIds, int modelMonsterCount, int monsterIds, int monsterIdCount);
extern "C" void RebuildEnemyAsNextMonster_ov000_02161c0c(void* battleScene, int combatantIndex);
extern "C" void ArrangeEnemyLineup_ov000_021677fc(void* battleScene);
extern "C" void MoveAllCombatantsToLineupPositions_ov000_02167e6c(unsigned char*);
struct Vector3i;

#if defined(jpn)
#define data_ov025_021eef18 data_ov025_021ef200
#define data_ov025_021eef30 data_ov025_021ef218
#endif
extern const unsigned short data_ov025_021eef18[5];
extern const unsigned short data_ov025_021eef30[7];

// USA: RunBACTMergeSlimesCommand_ov025_021e7890
extern "C" ARM int RunBACTMergeSlimesCommand_ov025_021e7890(int command, Struct_ov025_021e7890_2* action) {
    Struct_ov025_021e7890_8 savedBattleState;
    short monsterIds[10];
    Struct_ov025_021e7890_5* battleDataTableView;
    int i;
    Struct_ov025_021e7890_4* gameResources;
    Struct_ov025_021e7890_6* battleSetup;
    GameState* gameState;
    void* battleScene;
    Struct_ov000_0215440c_4* actor;
    unsigned char modelMonsterCount;
    unsigned char monsterIdCount;
    gameResources = (Struct_ov025_021e7890_4*)GetGameResources();
    gameState = GameState::GetInstance();
    battleSetup = func_ov017_021b8478(gameResources->unknown_3000_.pBattleManager_718_);
    battleScene = GetBattleScene_ov000_02160130();
    actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    if (actor == 0) return 1;
    Struct_ov025_021e7890* actorObject = (Struct_ov025_021e7890*)gameState->GetCombatantByIndex(actor->combatantIndex_20_);
    if (actorObject == 0) return 1;
    Struct_ov025_021e7890_8* battleState = actorObject->pBattleState_13c_;
    if (battleState == 0) return 1;
    *(Struct_ov025_021e7890_7*)&savedBattleState = *(Struct_ov025_021e7890_7*)battleState;
    __clear(monsterIds, 0x14);
    if (action->actionId_0_ == 0x153) {
        memcpy(monsterIds, data_ov025_021eef18, 0xa);
        modelMonsterCount = 1;
        monsterIdCount = 5;
    } else if (action->actionId_0_ == 0x31a) {
        memcpy(monsterIds, data_ov025_021eef30, 0xe);
        modelMonsterCount = 3;
        monsterIdCount = 7;
    } else {
        return 1;
    }
    battleDataTableView = &battleSetup->unknown_284_;
    int battleDataCount = GetMonsterBattleDataCount_02070fe4(&battleDataTableView->monsterBattleDataTable_400_.header_0_);
    for (int j = 0; j < battleDataCount; j++) {
        Struct_02070f98* battleData = GetMonsterBattleDataByIndex_02070f98(&battleDataTableView->monsterBattleDataTable_400_, j);
        if (battleData == 0) continue;
        int isNewMonsterId = 1;
        short* knownMonsterId = monsterIds;
        int knownMonsterIndex = 0;
        while (knownMonsterIndex < monsterIdCount) {
            if (battleData->monsterId_0_0_ == *knownMonsterId) {
                isNewMonsterId = 0;
                break;
            }
            knownMonsterIndex = knownMonsterIndex + 1;
            knownMonsterId = knownMonsterId + 1;
        }
        if (isNewMonsterId) {
            monsterIds[monsterIdCount++] = battleData->monsterId_0_0_;
        }
    }
    ReloadBattleMonsters_ov025_021e771c(monsterIds, modelMonsterCount, (int)monsterIds, monsterIdCount);
    RebuildEnemyAsNextMonster_ov000_02161c0c(battleScene, actor->combatantIndex_20_);
    for (i = 0; i < 8; i++) {
        short combatantIndex = (short)(i + 0xc0);
        if (actor->combatantIndex_20_ != combatantIndex) ClearGameObjectByIndex_0200fd48(gameState, combatantIndex);
    }
    ArrangeEnemyLineup_ov000_021677fc(battleScene);
    MoveAllCombatantsToLineupPositions_ov000_02167e6c((unsigned char*)battleScene);
    Struct_ov025_021e7890* mergedSlime = (Struct_ov025_021e7890*)gameState->GetCombatantByIndex(actor->combatantIndex_20_);
    if (mergedSlime != 0) {
        Struct_ov025_021e7890_8* mergedBattleState = mergedSlime->pBattleState_13c_;
        if (mergedBattleState != 0) {
            *(Vector3i*)mergedBattleState->cellPosition_10_ = *(Vector3i const*)savedBattleState.cellPosition_10_;
            mergedBattleState->cell_1c_ = savedBattleState.cell_1c_;
            mergedBattleState->destinationCell_1d_ = savedBattleState.destinationCell_1d_;
            mergedBattleState->reservedCell_1e_ = savedBattleState.reservedCell_1e_;
            mergedBattleState->targetCell_1f_ = savedBattleState.targetCell_1f_;
            mergedBattleState->flags_20_ = savedBattleState.flags_20_;
            mergedBattleState->targetIndex_4c_ = savedBattleState.targetIndex_4c_;
            mergedBattleState->nearestOpponentIndex_4d_ = savedBattleState.nearestOpponentIndex_4d_;
        }
    }
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
