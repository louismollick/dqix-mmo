#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: GetCanvassMapAndChoosingFlag_020119f8
extern "C" ARM unsigned char GetCanvassMapAndChoosingFlag_020119f8(char* gameState, void* canvassMap) {
    if (canvassMap != NULL) {
#if defined(jpn)
        VectorizedInvertedMemcpy(gameState + 0x6202, canvassMap, 0x1c);
#else
        VectorizedInvertedMemcpy(gameState + 0x6482, canvassMap, 0x1c);
#endif
    }
#if defined(jpn)
    return *(unsigned char*)(gameState + 0x6200);
#else
    return *(unsigned char*)(gameState + 0x6480);
#endif
}
