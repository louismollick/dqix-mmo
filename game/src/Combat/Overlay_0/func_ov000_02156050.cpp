#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsInactive_ov000_02156050
extern "C" ARM int IsInactive_ov000_02156050(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 0) & 0x80000) != 0;
}
