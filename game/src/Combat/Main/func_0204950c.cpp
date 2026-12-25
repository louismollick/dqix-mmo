#include <globaldefs.h>

// USA: ClearCombatantSidestepAfterPath_0204950c
extern "C" ARM void ClearCombatantSidestepAfterPath_0204950c(unsigned char* combatant) {
    int* battleState = *(int**)(combatant + 0x13c);
    battleState[8] &= ~0x40;
}
