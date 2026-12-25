#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Combat/CombatantMotion.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_0203dd20_2 {
    char unknown_0_[0xc];
    Struct_0203dd20* npcs_c_[0x20];
};

// USA: UpdateNPCs_0203dd20
extern "C" ARM void UpdateNPCs_0203dd20(struct Struct_0203dd20_2* npcManager) {
    GameState* gameState;
    void* camera;
    int deltaTime;
    unsigned int tickCount;
    int i;
    gameState = GameState::GetInstance();
    camera = func_020100bc(gameState);
    deltaTime = gameState->GetEffectiveDeltaTime();
    tickCount = gameState->GetTickCount();
    for (i = 0; i < 0x20; i++) {
        Struct_0203dd20* npc = npcManager->npcs_c_[i];
        if (npc != NULL && !(npc->flags_0_ & 0x8000)) {
            func_02040c2c(npc, camera, deltaTime, tickCount);
        }
    }
}
