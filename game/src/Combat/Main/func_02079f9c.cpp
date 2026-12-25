#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearBattleActionTables_02079f9c
extern "C" ARM void ClearBattleActionTables_02079f9c(char* actionTables) {
    memset(actionTables + 0xc, 0, 0xc);
    memset(actionTables + 0x24, 0, 0xc);
}
