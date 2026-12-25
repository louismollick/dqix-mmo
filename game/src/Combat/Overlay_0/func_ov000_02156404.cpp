#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasRoughNTumble_ov000_02156404
extern "C" ARM int HasRoughNTumble_ov000_02156404(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 4) & 0x400) != 0;
}
