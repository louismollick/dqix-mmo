#include <globaldefs.h>

// USA: SetCombatantTarget_02049458
extern "C" ARM void SetCombatantTarget_02049458(unsigned char* combatant, unsigned char targetIndex) {
    unsigned char* battleState = *(unsigned char**)(combatant + 0x13c);
    if (battleState != 0) {
        battleState[0x4c] = targetIndex;
    }
}
