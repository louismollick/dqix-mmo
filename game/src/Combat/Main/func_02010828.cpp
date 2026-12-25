#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: GetParty_02010828
extern "C" ARM void* GetParty_02010828(GameState* gameState) {
    return (char*)gameState + 0x2a04;
}
