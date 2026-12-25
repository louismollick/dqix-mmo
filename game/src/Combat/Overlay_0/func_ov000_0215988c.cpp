#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasFeelTheBurn_ov000_0215988c
extern "C" ARM int HasFeelTheBurn_ov000_0215988c(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x10000000) != 0;
}
