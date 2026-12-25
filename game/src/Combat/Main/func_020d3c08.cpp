#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearNPCCompanionTable_020d3c08
extern "C" ARM void ClearNPCCompanionTable_020d3c08(char* companionTable) {
    memset(companionTable, 0, 0xb4);
    *(int*)(companionTable + 0xb4) = 0;
}
