#include <globaldefs.h>

// USA: SetCombatantSidestepAfterPath_020494f8
extern "C" ARM void SetCombatantSidestepAfterPath_020494f8(unsigned char* combatant) {
    int* battleState = *(int**)(combatant + 0x13c);
    battleState[8] |= 0x40;
}
