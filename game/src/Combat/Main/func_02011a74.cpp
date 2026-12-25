#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetTreasureMapRequestName_02011a74
extern "C" ARM void SetTreasureMapRequestName_02011a74(char* gameState, unsigned int partIndex, const char* mapName) {
    if (mapName == NULL) return;
#if defined(jpn)
    char* nameBuffer = gameState + 0x621e;
#else
    char* nameBuffer = gameState + 0x649e;
#endif
    if (nameBuffer == NULL) return;
    if (partIndex > 3) return;
#if defined(jpn)
    nameBuffer += partIndex * 32;
#endif
    strcpy(nameBuffer, mapName);
}
