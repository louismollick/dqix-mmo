#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: GetOwnPartyLeaderObjectIndex_020100b0
extern "C" ARM unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState) {
    return gameState->unknownObjectIndex_397c_;
}
