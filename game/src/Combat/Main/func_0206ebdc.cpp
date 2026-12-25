#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearZoneTalkCounts_0206ebdc
extern "C" ARM void* ClearZoneTalkCounts_0206ebdc(unsigned char* talkCounts) {
    return memset(talkCounts + 0x80, 0, 0x80);
}
