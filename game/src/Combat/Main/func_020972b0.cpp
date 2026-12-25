#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearMonsterListTable_020972b0
extern "C" ARM void ClearMonsterListTable_020972b0(int* monsterListTable) {
    *monsterListTable = 0;
    memset(monsterListTable + 1, 0, 0xc);
}
