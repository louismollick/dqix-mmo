#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsEnraged_ov000_02155154
extern "C" ARM int IsEnraged_ov000_02155154(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 4) & 0x1000) != 0;
}
