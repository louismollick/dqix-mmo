#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasSpellResistanceBuff_ov000_021599ac
extern "C" ARM int HasSpellResistanceBuff_ov000_021599ac(GameObject* combatant) {
    return (*(int*)((char*)combatant->currentStats_ + 0x14) & 0x10000) != 0;
}
