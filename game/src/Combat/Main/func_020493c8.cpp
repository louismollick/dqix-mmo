#include <globaldefs.h>

// USA: GetCombatantDestinationCell_020493c8
extern "C" ARM int GetCombatantDestinationCell_020493c8(unsigned char* combatant) {
    unsigned char* battleState = *(unsigned char**)(combatant + 0x13c);
    return battleState != 0 ? battleState[0x1d] : 0xff;
}
