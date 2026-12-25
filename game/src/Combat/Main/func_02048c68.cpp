#include <globaldefs.h>

// USA: IsCombatantShownIncapacitated_02048c68
extern "C" ARM int IsCombatantShownIncapacitated_02048c68(unsigned char* combatant) {
    int* battleState = *(int**)(combatant + 0x13c);
    if (battleState != 0) {
        return (battleState[8] & 0x100) != 0;
    }
    return 0;
}
