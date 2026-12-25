#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);

// USA: IsProtagonistOrProtagonistCompanion_ov000_0215fd24
extern "C" ARM int IsProtagonistOrProtagonistCompanion_ov000_0215fd24(int unused, int index) {
    GameState* gameState = GameState::GetInstance();
    if (index == GetProtagonistObjectIndex_020100a8(gameState)) return 1;
    GameObject* companion = GetCompanionByIndex_0200ff58(gameState, index);
    if (companion != NULL) {
        int leaderObjectIndex = GetLeaderObjectIndex_020546a8(companion);
        if (leaderObjectIndex == GetProtagonistObjectIndex_020100a8(gameState)) return 1;
    }
    return 0;
}
