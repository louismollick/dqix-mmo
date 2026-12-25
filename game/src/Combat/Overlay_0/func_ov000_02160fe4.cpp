#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void func_02048690(GameObject* arg0);

// USA: UpdateBattleEnemies_ov000_02160fe4
extern "C" ARM void UpdateBattleEnemies_ov000_02160fe4(void*) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < 8; i++) {
        GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, i + 0xc0);
        if (enemy != 0) func_02048690(enemy);
    }
}
