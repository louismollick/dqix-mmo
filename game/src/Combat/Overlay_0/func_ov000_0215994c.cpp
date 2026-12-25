#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasAgilityBuff_ov000_0215994c
extern "C" ARM int HasAgilityBuff_ov000_0215994c(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x1000) != 0;
}
