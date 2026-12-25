#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearPartyMemberColorPalettes_020a6180
extern "C" ARM void ClearPartyMemberColorPalettes_020a6180(void* palettes) {
    memset(palettes, 0, 0x200);
}
