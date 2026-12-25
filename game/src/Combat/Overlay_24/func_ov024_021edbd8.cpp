#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: HasFeelTheBurn_ov024_021edbd8
extern "C" ARM int HasFeelTheBurn_ov024_021edbd8(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x10000000) != 0;
}
