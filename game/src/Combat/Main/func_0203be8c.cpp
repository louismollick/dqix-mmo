#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearSpriteTextSlot_0203be8c
extern "C" ARM void ClearSpriteTextSlot_0203be8c(char* slot) {
#if defined(jpn)
    *(short*)slot = -1;
    *(short*)(slot + 2) = -1;
    memset(slot + 4, 0, 10);
    slot[0xe] = 0;
#else
    memset(slot, 0, 0x20);
    slot[0x20] = 0;
    slot[0x21] = 0;
    *(short*)(slot + 0x22) = -1;
    slot[0x24] = 0;
#endif
}
