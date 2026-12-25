#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: SetMenuOutsideTouchAction_ov023_021f6e90
extern "C" ARM void SetMenuOutsideTouchAction_ov023_021f6e90(char* objectList, int index, const void* action) {
    if (index >= 3) return;
    VectorizedInvertedMemcpy(action, objectList + 0x30 + index * 0x16, 0x16);
}
