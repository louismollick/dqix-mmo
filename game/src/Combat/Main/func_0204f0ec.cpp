#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearTextWindowEntryRects_0204f0ec
extern "C" ARM void ClearTextWindowEntryRects_0204f0ec(char* textWindow) {
    memset(textWindow + 0xc, 0, 0x24);
    memset(textWindow + 0x30, 0, 0x24);
    memset(textWindow + 0x54, 0, 0x24);
    memset(textWindow + 0x78, 0, 0x24);
}
