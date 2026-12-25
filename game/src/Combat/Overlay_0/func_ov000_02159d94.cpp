#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);

struct Struct_ov000_02159d94 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 3;
    unsigned int actionChoiceTiming_10_3_ : 2;
    unsigned int unknown_10_5_ : 27;
};

// USA: GetEnemyActionChoiceTiming_ov000_02159d94
extern "C" ARM int GetEnemyActionChoiceTiming_ov000_02159d94(void* battle, int enemyIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, enemyIndex);
    struct Struct_ov000_02159d94* monsterBattleData = *(struct Struct_ov000_02159d94**)((char*)enemy + 0x148);
    return monsterBattleData->actionChoiceTiming_10_3_;
}
