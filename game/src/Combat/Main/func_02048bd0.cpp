#include <globaldefs.h>

// USA: IsCombatantImmobile_02048bd0
extern "C" ARM int IsCombatantImmobile_02048bd0(unsigned char* combatant) {
    int* battleState = *(int**)(combatant + 0x13c);
    if (battleState != 0) {
        return (battleState[8] & 0x80) != 0;
    }
    return 0;
}
