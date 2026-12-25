#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasLeftBattle_ov024_021e6798
extern "C" ARM int HasLeftBattle_ov024_021e6798(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x18) & 0x2000) != 0;
}
