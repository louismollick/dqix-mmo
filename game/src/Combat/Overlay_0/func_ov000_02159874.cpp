#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: IsReflecting_ov000_02159874
extern "C" ARM int IsReflecting_ov000_02159874(GameObject* combatant) {
    return (*(unsigned int*)((char*)combatant->currentStats_ + 0x14) & 0x200) != 0;
}
