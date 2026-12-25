#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsDazzled_ov000_02156b20
extern "C" ARM int IsDazzled_ov000_02156b20(GameObject* combatant) {
    return (*(unsigned int*)(combatant->currentStats_->unk1 + 0) & 0x40) != 0;
}
