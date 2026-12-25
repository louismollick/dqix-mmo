#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetFollowTrail_02039d24
extern "C" ARM void ResetFollowTrail_02039d24(unsigned char* object) {
    object[0x1cb] = 0;
    object[0x1cc] = 0;
    object[0x1cd] = 0;
    memset(object + 0x1d0, 0, 0x80);
}
