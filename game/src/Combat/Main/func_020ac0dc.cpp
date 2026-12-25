#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

// USA: ClearAlchemyRecipeEntries_020ac0dc
extern "C" ARM int ClearAlchemyRecipeEntries_020ac0dc() {
    GameState* gameState = GameState::GetInstance();
    memset((char*)gameState + 0x7ac4, 0, 0x3ae);
    return 1;
}
