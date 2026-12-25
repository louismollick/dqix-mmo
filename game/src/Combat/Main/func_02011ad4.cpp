#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: ClearPendingMapName_02011ad4
extern "C" ARM void ClearPendingMapName_02011ad4(char* gameState) {
    VectorizedMemset(gameState + 0x649e, 0, 0x40);
}
