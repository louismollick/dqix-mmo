#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearNounTable_020e5280
extern "C" ARM void ClearNounTable_020e5280(void* nounTable) {
    memset(nounTable, 0, 4);
}
