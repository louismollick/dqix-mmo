#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02010088;
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject* combatant);

// USA: ReplaceUnavailableTargetIndex_ov000_02153cc0
extern "C" ARM void ReplaceUnavailableTargetIndex_ov000_02153cc0(int battle, int replacementIndex, int* targetIndex) {
    short combatantIndex = (short)(*(int*)targetIndex);
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
    if (combatant != NULL && IsDead_02010088((struct Struct_02010088*)combatant) == 0 && HasLeftBattle_ov000_02153c0c(combatant) == 0) return;
    *targetIndex = replacementIndex;
}
