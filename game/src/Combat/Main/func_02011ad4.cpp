#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: ClearPendingMapName_02011ad4
extern "C" ARM void ClearPendingMapName_02011ad4(char* gameState) {
#if defined(jpn)
    VectorizedMemset(gameState + 0x621e, 0, 0x80);
#else
    VectorizedMemset(gameState + 0x649e, 0, 0x40);
#endif
}
