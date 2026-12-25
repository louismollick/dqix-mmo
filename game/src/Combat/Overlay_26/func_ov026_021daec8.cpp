#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

struct Combatant_02049b54_2;
struct Struct_02033834;
struct Struct_02010088;

struct Struct_ov000_02161e30 {
    char unknown_0_[0x8e20];
    int turnCount_8e20_;
};

struct Struct_ov026_021daec8 {
    char unknown_0_[0x240];
    Vector3fix lineupEye_240_;
};

struct Struct_02049b54_3 {
    Vector3fix unknown_0_;
};

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" Struct_02049b54_3 GetCombatantLineupPosition_02049b54(Combatant_02049b54_2* combatant);
extern "C" void SetFacingInstantly_02033874(Struct_02033834* object, int angle);
extern "C" void SetCombatantLineupFacing_02049bac(unsigned char* combatant, int* rotation);
extern "C" int IsDead_02010088(Struct_02010088* object);

extern "C" {
void __clear(void* arg0, int arg1);
int CollectEnemyCombatantIndices_ov000_0215eb1c(Struct_ov000_02161e30*, short*, int, int);
void func_0203232c(int*, int);
}

// USA: TurnEnemiesTowardCamera_ov026_021daec8
extern "C" ARM void TurnEnemiesTowardCamera_ov026_021daec8(Struct_ov000_02161e30* battle, Struct_ov026_021daec8* battleCamera, int isAnimationStaggered) {
    short enemyIndices[8];
    GameState* gameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)gameState);

    int enemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, enemyIndices, 8, 0);
    int turnedEnemyCount = 0;
    Vector3fix lineupEye = battleCamera->lineupEye_240_;
    int turnedEnemyIndices[8];
    int eyeZ = lineupEye.z;

    for (int i = 0; i < enemyCount; i++) {
        GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, enemyIndices[i]);
        if (enemy != NULL) {
            Vector3fix facedPoint;
            __clear(&facedPoint, sizeof(facedPoint));
            facedPoint.z = eyeZ;

            Vector3fix lineupPosition = GetCombatantLineupPosition_02049b54((Combatant_02049b54_2*)enemy).unknown_0_;
            lineupPosition.y = 0;

            Vector3fix direction;
            Vector3fix_Subtract(&facedPoint, &lineupPosition, &direction);
            direction.y = 0;
            Vector3fix_Normalize(&direction, &direction);
            fix32_t facing = fix32_Atan2(direction.x, direction.z);
            SetFacingInstantly_02033874((Struct_02033834*)enemy, facing);

            Vector3fix rotation;
            __clear(&rotation, sizeof(rotation));
            rotation.y = facing;
            SetCombatantLineupFacing_02049bac((unsigned char*)enemy, &rotation.x);

            turnedEnemyIndices[turnedEnemyCount++] = enemyIndices[i];
        }
    }

    if (isAnimationStaggered && battle->turnCount_8e20_ > 0) {
        func_0203232c(turnedEnemyIndices, turnedEnemyCount);
        for (int i = 0; i < turnedEnemyCount; i++) {
            GameObject* animatedEnemy = GetEnemyByIndex_0200fea4(gameState, turnedEnemyIndices[i]);
            if (animatedEnemy != NULL && !animatedEnemy->obj3D_.IsTransitioningAnimations() && !IsDead_02010088((Struct_02010088*)animatedEnemy)) {
                animatedEnemy->obj3D_.SetNormalizedAnimationTime(0x1000 / turnedEnemyCount * i);
                animatedEnemy->obj3D_.AdvanceAnimations();
            }
        }
    }
}
