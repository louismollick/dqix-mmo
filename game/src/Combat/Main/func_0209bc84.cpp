#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearFieldEncounterGroups_0209bc84
extern "C" ARM void ClearFieldEncounterGroups_0209bc84(void* groups) {
    memset(groups, 0, 0xc0);
}
