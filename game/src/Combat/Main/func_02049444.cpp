#include <globaldefs.h>

// USA: GetCombatantPathCellCount_02049444
extern "C" ARM int GetCombatantPathCellCount_02049444(unsigned char* combatant) {
    unsigned char* battleState = *(unsigned char**)(combatant + 0x13c);
    return battleState != 0 ? battleState[0x34] : 0;
}
