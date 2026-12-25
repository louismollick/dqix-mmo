#include <globaldefs.h>

// USA: IsCombatantFacingFixed_02048c10
extern "C" ARM int IsCombatantFacingFixed_02048c10(unsigned char* combatant) {
    int* battleState = *(int**)(combatant + 0x13c);
    if (battleState != 0) {
        return (battleState[8] & 0x200) != 0;
    }
    return 0;
}
