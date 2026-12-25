#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsConfused_ov000_021543f4
extern "C" ARM int IsConfused_ov000_021543f4(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 0) & 0x20) != 0;
}
