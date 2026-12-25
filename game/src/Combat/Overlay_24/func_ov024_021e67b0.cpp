#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasPincushion_ov024_021e67b0
extern "C" ARM int HasPincushion_ov024_021e67b0(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x18) & 0x20) != 0;
}
