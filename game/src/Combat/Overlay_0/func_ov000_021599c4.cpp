#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasBreathResistanceBuff_ov000_021599c4
extern "C" ARM int HasBreathResistanceBuff_ov000_021599c4(GameObject* combatant) {
    return (*(int*)((char*)combatant->currentStats_ + 0x14) & 0x20000) != 0;
}
