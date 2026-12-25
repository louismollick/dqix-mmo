#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasBlockChanceBuff_ov000_02156258
extern "C" ARM int HasBlockChanceBuff_ov000_02156258(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 4) & 0x1) != 0;
}
