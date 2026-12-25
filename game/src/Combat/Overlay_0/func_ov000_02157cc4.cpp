#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasTension_ov000_02157cc4
extern "C" ARM int HasTension_ov000_02157cc4(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 0) & 0x800000) != 0;
}
