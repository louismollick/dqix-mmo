#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearActionTables_020798b8
extern "C" ARM void ClearActionTables_020798b8(char* actionTables) {
    memset(actionTables, 0, 0xc);
    memset(actionTables + 0xc, 0, 0xc);
    memset(actionTables + 0x18, 0, 0xc);
    memset(actionTables + 0x24, 0, 0xc);
}
