#include <globaldefs.h>

// USA: SetCombatantDestinationCell_020493b8
extern "C" ARM void SetCombatantDestinationCell_020493b8(unsigned char* combatant, unsigned char cell) {
    unsigned char* battleState = *(unsigned char**)(combatant + 0x13c);
    if (battleState != 0) {
        battleState[0x1d] = cell;
    }
}
