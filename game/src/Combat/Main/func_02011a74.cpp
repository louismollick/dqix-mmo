#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetTreasureMapRequestName_02011a74
extern "C" ARM void SetTreasureMapRequestName_02011a74(char* gameState, unsigned int partIndex, const char* mapName) {
    if (mapName == NULL) return;
    char* nameBuffer = gameState + 0x649e;
    if (nameBuffer == NULL) return;
    if (partIndex > 3) return;
    strcpy(nameBuffer, mapName);
}
