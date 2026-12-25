#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);

// USA: GetDampedEnemySizeScale_ov000_0216352c
extern "C" ARM short GetDampedEnemySizeScale_ov000_0216352c(int combatantIndex, float threshold, float excessScale) {
    GameState* gameState = GameState::GetInstance();
    int isEnemyIndex = (combatantIndex >= 0xc0 && combatantIndex <= 0xc7);
    if (!(isEnemyIndex && gameState != NULL)) {
        return 0x10a;
    }
    GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, combatantIndex);
    if (enemy == NULL) {
        return 0x10a;
    }
    short sizeScale = *(short*)((char*)enemy + 0x100 + 0x8e);
    int fixedThreshold = (int)(threshold * 4096.0f);
    if (sizeScale <= fixedThreshold) {
        return sizeScale;
    }
    int fixedExcessScale = (int)(excessScale * 4096.0f);
    int excess = sizeScale - fixedThreshold;
    int scaledExcess = (int)(((long long)excess * fixedExcessScale + 0x800) >> 12);
    return (short)(fixedThreshold + scaledExcess);
}
