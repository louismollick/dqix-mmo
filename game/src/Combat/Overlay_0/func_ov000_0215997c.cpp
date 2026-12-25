#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasMagicalMightBuff_ov000_0215997c
extern "C" ARM int HasMagicalMightBuff_ov000_0215997c(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x4000) != 0;
}
