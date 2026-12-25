#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasRotstopper_ov024_021edbf0
extern "C" ARM int HasRotstopper_ov024_021edbf0(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x20000000) != 0;
}
