#include <globaldefs.h>

// USA: SetCombatantFirstBACTEntry_ov000_02165480
extern "C" ARM void SetCombatantFirstBACTEntry_ov000_02165480(void* combatant, int firstBACTEntry) {
    int* battleState = *(int**)((char*)combatant + 0x13c);
    if (battleState != NULL) {
        *battleState = firstBACTEntry;
    }
}
