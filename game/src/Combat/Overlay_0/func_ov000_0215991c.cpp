#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasAttackBuff_ov000_0215991c
extern "C" ARM int HasAttackBuff_ov000_0215991c(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x400) != 0;
}
