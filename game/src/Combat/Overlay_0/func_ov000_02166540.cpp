#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_ov000_02166540 {
    unsigned short unknown_0_0_ : 15;
    unsigned short canTurn_1_7_ : 1;
    unsigned char unknown_2_[0xe];
    unsigned int unknown_10_0_ : 28;
    unsigned int canMove_13_4_ : 1;
    unsigned int unknown_13_5_ : 3;
};
struct Struct_ov000_02166540_4 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[4];
    Struct_ov000_02166540* pMonsterBattleData_b0_;
};
struct Struct_ov000_02166540_5 {
    unsigned char unknown_0_[0x36];
    unsigned short transformMonsterId_36_;
    unsigned char unknown_38_[0x6c];
};
struct Struct_ov000_02166540_7 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[4];
    unsigned short turnSpeed_b0_;
    unsigned char unknown_b2_[0x10];
    unsigned char flags_c2_;
    unsigned char unknown_c3_[0x75];
    Struct_ov000_02166540_5* pCurrentStats_138_;
    unsigned char unknown_13c_[0x40];
    unsigned char groupIndex_17c_;
    unsigned char unknown_17d_[0x13];
};
struct Struct_ov000_02166540_8 { unsigned char unknown_0_[0x70]; };
struct Struct_ov000_02166540_9 {
    unsigned char unknown_0_[0x400];
    unsigned char monsterTable_400_[0xc];
    unsigned char unknown_40c_[0xc];
};
struct Struct_ov000_02166540_2 {
    union {
        struct {
            unsigned char unknown_0_[0x158];
            Struct_ov000_02166540_5 enemyCurrentStats_158_[8];
            unsigned char unknown_678_[0xc];
            unsigned char monsterBattleDataTable_684_[0xc];
        };
        struct {
            unsigned char unknown1_0_[0x278];
            Struct_ov000_02166540_9 unknown_278_;
        };
    };
};
struct Struct_ov000_02161c0c_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x21c];
#else
    unsigned char unknown1_0_[0x2a0];
#endif
    Struct_ov000_02166540_2* pBattleSetup_2a0_;
    unsigned char unknown_2a4_[0xc14];
    Struct_ov000_02166540_4* pEnemyModels_eb8_[4];
    unsigned short currentZoneID_ec8_;
#if defined(jpn)
    unsigned char unknown_e46_[0x6014 - 0xe46];
#else
    unsigned char unknown_eca_[0x4f5a];
#endif
    Struct_ov000_02166540_7 enemies_5e24_[8];
    Struct_ov000_02166540_8 enemyBattleStates_6aa4_[8];
};
struct Struct_02070b6c_3;
struct Struct_0204887c;
struct Struct_0206f01c_2;
struct Struct_02010604;
struct Struct_ov000_02166540_3 {
    unsigned char unknown_0_[0xc];
    short radius_c_;
};
extern "C" void InitEnemy_02048614(unsigned char*);
extern "C" void SetCombatantBattleState_02049c88(Struct_ov000_02166540_7*, Struct_ov000_02166540_8*);
extern "C" void CloneEnemyObject_02048588(unsigned char*, unsigned char*);
extern "C" void BuildEnemyName_020488ec(char*);
extern "C" char* FindMonsterBattleData_02070fd0(Struct_02070b6c_3*, int);
extern "C" void func_0204887c(Struct_0204887c*, char*);
extern "C" void func_02048bb8(unsigned char*);
extern "C" void func_02048bf8(unsigned char*);
extern "C" Struct_ov000_02166540_3* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" void StageEnemyTexturePalette_ov000_02166784(Struct_ov000_02161c0c_3*, unsigned char*, unsigned char*);
extern "C" int func_ov000_02167c28(unsigned char*, int);
extern "C" void SetCombatantAppearanceFlags_ov017_02191aac(void*, int, int, int);

// USA: SpawnBattleEnemy_ov000_02166540
extern "C" ARM void SpawnBattleEnemy_ov000_02166540(Struct_ov000_02161c0c_3* battleScene, int combatantIndex, int monsterId, unsigned char groupIndex) {
    if (combatantIndex < 0xc0 || combatantIndex > 0xc7) return;
    GameState* gameState = GameState::GetInstance();
    void* gameResources = GetGameResources();
    Struct_ov000_02166540_9* monsterTableView = &battleScene->pBattleSetup_2a0_->unknown_278_;
    int enemySlot = combatantIndex - 0xc0;
    Struct_ov000_02166540_4* enemyModel = 0;
    for (int i = 0; i < 4; i++) {
        Struct_ov000_02166540_4* candidateModel = battleScene->pEnemyModels_eb8_[i];
        if (candidateModel && monsterId == candidateModel->obj3D_0_.unknown_2_) {
            enemyModel = candidateModel;
            break;
        }
    }
    if (!enemyModel) return;
    Struct_ov000_02166540_7* enemy = &battleScene->enemies_5e24_[enemySlot];
    if (!enemy) return;
    InitEnemy_02048614((unsigned char*)enemy);
    Struct_ov000_02166540_8* battleState = &battleScene->enemyBattleStates_6aa4_[enemySlot];
    if (!battleState) return;
    SetCombatantBattleState_02049c88(enemy, battleState);
    enemy->flags_c2_ |= 0x20;
    CloneEnemyObject_02048588((unsigned char*)enemyModel, (unsigned char*)enemy);
    enemy->obj3D_0_.SetField06(battleScene->currentZoneID_ec8_);
    enemy->groupIndex_17c_ = groupIndex;
    enemy->pCurrentStats_138_ = &battleScene->pBattleSetup_2a0_->enemyCurrentStats_158_[enemySlot];
    BuildEnemyName_020488ec((char*)enemy);
    if (enemy->pCurrentStats_138_->transformMonsterId_36_) {
        char* transformBattleData = FindMonsterBattleData_02070fd0((Struct_02070b6c_3*)battleScene->pBattleSetup_2a0_->monsterBattleDataTable_684_, enemy->pCurrentStats_138_->transformMonsterId_36_);
        if (transformBattleData) func_0204887c((Struct_0204887c*)enemy, transformBattleData);
    }
    enemy->obj3D_0_.EnableFlag(8);
    Struct_ov000_02166540* modelBattleData = enemyModel->pMonsterBattleData_b0_;
    if (modelBattleData) {
        if (!modelBattleData->canMove_13_4_) func_02048bb8((unsigned char*)enemy);
        if (!modelBattleData->canTurn_1_7_) func_02048bf8((unsigned char*)enemy);
    }
    Struct_ov000_02166540_3* monsterData = FindMonsterData_0206f4f0((Struct_0206f01c_2*)monsterTableView->monsterTable_400_, (short)monsterId);
    if (monsterData) {
        int radius = monsterData->radius_c_ << 2;
        unsigned int turnSpeed = 0x324;
        if (radius >= 0x4000) turnSpeed = 0xc9;
        else if (radius >= 0x3000) turnSpeed = 0x10c;
        else if (radius >= 0x2000) turnSpeed >>= 1;
        enemy->turnSpeed_b0_ = turnSpeed;
    }
    SetMotion_02033b88((Struct_02010604*)enemy, 0);
    SetGameObjectByIndex_0200fd38(gameState, combatantIndex, (GameObject*)enemy);
    StageEnemyTexturePalette_ov000_02166784(battleScene, (unsigned char*)enemyModel, (unsigned char*)enemy);
    func_ov000_02167c28((unsigned char*)battleScene, combatantIndex);
    GameObject* spawnedCombatant = gameState->GetCombatantByIndex(combatantIndex);
    if (spawnedCombatant) {
        struct Struct_ov000_02166540_6 { unsigned char unknown_0_[0x14]; unsigned int statusFlags_14_; };
        if (((Struct_ov000_02166540_6*)spawnedCombatant->currentStats_)->statusFlags_14_ & 0x1000000) SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 1, combatantIndex, 4);
    }
}
