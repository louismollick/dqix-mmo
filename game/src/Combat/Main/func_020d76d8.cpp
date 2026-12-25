#include <globaldefs.h>

// USA: MarkCombatantHidden_020d76d8
extern "C" ARM void MarkCombatantHidden_020d76d8(unsigned char* combatantSlots, int combatantIndex) {
    combatantSlots += 0xa00;
    if (combatantIndex >= 0xc0) {
        combatantIndex -= 0xbc;
    }
    *(unsigned short*)(combatantSlots + 0x26) &= ~(1 << combatantIndex);
}
