#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: ResetOutsideTouchAction_ov023_021f6788
extern "C" ARM void ResetOutsideTouchAction_ov023_021f6788(char* action) {
    VectorizedMemset(action, 0, 0x16);
    *(short*)(action + 0x12) = -1;
    *(short*)(action + 0x14) = -1;
}
