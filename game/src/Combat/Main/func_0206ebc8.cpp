#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearMapTalkCounts_0206ebc8
extern "C" ARM void* ClearMapTalkCounts_0206ebc8(void* talkCounts) {
    return memset(talkCounts, 0, 0x80);
}
