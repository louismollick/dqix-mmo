#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearFacilityTags_0206f510
extern "C" ARM void ClearFacilityTags_0206f510(char* facilityTags) {
    memset(facilityTags, 0, 4);
    *(int*)(facilityTags + 4) = 0;
    memset(facilityTags + 8, -1, 8);
    memset(facilityTags + 0x10, 0, 0x20);
}
