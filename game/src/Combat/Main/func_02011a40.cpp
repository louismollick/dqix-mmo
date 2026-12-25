#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "Grotto/Main/TreasureMapMetadata.h"

// USA: ClearCanvassMap_02011a40
extern "C" ARM void ClearCanvassMap_02011a40(char* gameState) {
    TreasureMapMetadata canvassMap;
    canvassMap.SetMapType(TreasureMapType_Invalid);
#if defined(jpn)
    VectorizedInvertedMemcpy(&canvassMap, gameState + 0x6202, 0x1c);
#else
    VectorizedInvertedMemcpy(&canvassMap, gameState + 0x6482, 0x1c);
#endif
}
