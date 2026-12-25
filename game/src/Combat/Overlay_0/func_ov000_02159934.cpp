#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasDefenseBuff_ov000_02159934
extern "C" ARM int HasDefenseBuff_ov000_02159934(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x800) != 0;
}
