#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasTwocusPocus_ov000_021599dc
extern "C" ARM int HasTwocusPocus_ov000_021599dc(GameObject* combatant) {
    return (*(int*)((char*)combatant->currentStats_ + 0x18) & 0x100) != 0;
}
