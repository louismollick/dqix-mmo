#include "battle-view.h"
#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: ClearGameObjectByIndex_0200fd48
extern "C" ARM void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index) {
    if (index >= 0xc0 && index < 0xc8 && BattleView::Enabled() && gameState->objects_[index])
        BattleView::Record(BattleView::Withdraw, index);
    gameState->objects_[index] = NULL;
}
