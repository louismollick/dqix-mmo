#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearMonsterInfoTable_02096fb0
extern "C" ARM void ClearMonsterInfoTable_02096fb0(void* monsterInfoTable) {
    memset(monsterInfoTable, 0, 0x10);
}
