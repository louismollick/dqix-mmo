#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_02049410 {
    char unknown_0_[0x13c];
    char* pBattleState_13c_;
};

// USA: SetCombatantPath_02049410
extern "C" ARM void SetCombatantPath_02049410(struct Struct_02049410* combatant, void* path, int pathCellCount) {
    if (combatant->pBattleState_13c_ == NULL) return;
    if ((unsigned int)pathCellCount >= 0x10) return;
    memcpy(combatant->pBattleState_13c_ + 0x24, path, pathCellCount);
    combatant->pBattleState_13c_[0x34] = (char)pathCellCount;
}
