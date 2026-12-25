#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: TryAddPartyGold_ov003_0215b580
extern "C" ARM int TryAddPartyGold_ov003_0215b580(void* church, int amount) {
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    int gold = *(int*)((char*)party + 0xf6c);
    if (gold < -amount) {
        return 0;
    }
    gold += amount;
    *(int*)((char*)party + 0xf6c) = gold;
    if ((unsigned int)gold > 0x98967f) {
        *(int*)((char*)party + 0xf6c) = 0x98967f;
    }
    return 1;
}
