#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasCharmBuff_ov000_02159964
extern "C" ARM int HasCharmBuff_ov000_02159964(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x2000) != 0;
}
