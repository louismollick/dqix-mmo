#include <globaldefs.h>
#include "GameState/GameState.h"

struct Combatant_02049b54_2;
struct Struct_02033834;

struct Struct_ov009_0218aa28 {
    fix32_t unknown_0_[3];
};

extern "C" void* GetBattleScene_ov000_02160130();
extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" void SetCombatantOnBattlefield_02049f28(unsigned char* combatant);
extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void GetCombatantLineupPosition_02049b54(struct Struct_ov009_0218aa28* combatant, struct Combatant_02049b54_2* arg1);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" void SetCombatantLineupFacing_02049bac(unsigned char* combatant, int* rotation);
extern "C" void RebuildEnemyAsNextMonster_ov000_02161c0c(void* battleScene, int combatantIndex);
extern "C" void func_ov000_02167fb0(void* arg0, GameObject* arg1);
extern "C" void ArrangeEnemyLineup_ov000_021677fc(void* battleScene);
extern "C" void* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" void __clear(void* arg0, int arg1);

extern char gAppearAnimationName_ov025_021ef802[];

struct Struct_ov025_021e604c {
    char unknown_0_[0x240];
    struct Struct_ov009_0218aa28 lineupEye_240_;
};

// USA: RunBACTPlaceCalledEnemiesCommand_ov025_021e604c
extern "C" ARM int RunBACTPlaceCalledEnemiesCommand_ov025_021e604c(void* command, int action, int motionQueue, void* battle) {
    int calledEnemyIndices[8];
    struct Struct_ov009_0218aa28 lineupPosition;
    Vector3fix rotation;
    Vector3fix direction;
    struct Struct_ov009_0218aa28 groundLineupPosition;
    Vector3fix facedPoint;
    struct Struct_ov009_0218aa28 lineupEye;
    short enemyIndices[8];
    int j;
    int eyeZ;
    int enemyCount;
    GameState* enemyGameState;
    GameState* gameState = GameState::GetInstance();
    void* battleScene = GetBattleScene_ov000_02160130();
    if (battleScene == NULL) {
        return 1;
    }
    int calledEnemyCount = CollectObjectIndicesBySelector_ov000_021820bc(battle, action, 0x18, (int)calledEnemyIndices);
    for (int i = 0; i < calledEnemyCount; i++) {
        GameObject* calledEnemy = gameState->GetCombatantByIndex(calledEnemyIndices[i]);
        if (calledEnemy != NULL) {
            RebuildEnemyAsNextMonster_ov000_02161c0c(battleScene, calledEnemyIndices[i]);
            SetCombatantOnBattlefield_02049f28((unsigned char*)calledEnemy);
            func_ov000_02167fb0(battleScene, calledEnemy);
            calledEnemy->obj3D_.MaybeSetRegularAnimation(gAppearAnimationName_ov025_021ef802, 1);
        }
    }
    ArrangeEnemyLineup_ov000_021677fc(battleScene);
    struct Struct_ov025_021e604c* camera = (struct Struct_ov025_021e604c*)GetBattleCamera_ov000_02160f14(battleScene);
    enemyGameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)enemyGameState);
    enemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, enemyIndices, 8, 0);
    lineupEye = camera->lineupEye_240_;
    eyeZ = lineupEye.unknown_0_[2];
    for (j = 0; j < enemyCount; j++) {
        GameObject* enemy = GetEnemyByIndex_0200fea4(enemyGameState, enemyIndices[j]);
        if (enemy != NULL) {
            __clear(&facedPoint, 0xc);
            facedPoint.z = eyeZ;
            GetCombatantLineupPosition_02049b54(&lineupPosition, (struct Combatant_02049b54_2*)enemy);
            groundLineupPosition = lineupPosition;
            groundLineupPosition.unknown_0_[1] = 0;
            Vector3fix_Subtract(&facedPoint, (Vector3fix*)&groundLineupPosition, &direction);
            direction.y = 0;
            Vector3fix_Normalize(&direction, &direction);
            int facing = fix32_Atan2(direction.x, direction.z);
            SetFacingInstantly_02033874((struct Struct_02033834*)enemy, facing);
            __clear(&rotation, 0xc);
            rotation.y = facing;
            SetCombatantLineupFacing_02049bac((unsigned char*)enemy, (int*)&rotation);
        }
    }
    return 1;
}
