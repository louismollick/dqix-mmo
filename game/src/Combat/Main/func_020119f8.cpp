#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: GetCanvassMapAndChoosingFlag_020119f8
extern "C" ARM unsigned char GetCanvassMapAndChoosingFlag_020119f8(char* gameState, void* canvassMap) {
    if (canvassMap != NULL) {
        VectorizedInvertedMemcpy(gameState + 0x6482, canvassMap, 0x1c);
    }
    return *(unsigned char*)(gameState + 0x6480);
}
