#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetZoneAndSavedCamera_02010768(void* gameState);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);

// USA: func_ov001_0215f930
extern "C" ARM int func_ov001_0215f930(void) {
    GameState* var0 = GameState::GetInstance();
    int* var1 = (int*)GetZoneAndSavedCamera_02010768(var0);
    int var2 = var1[1];
    if (var2 != 0) {
        SetCamera_020100c4(var0, var2);
        var1[1] = 0;
    }
    return 1;
}
