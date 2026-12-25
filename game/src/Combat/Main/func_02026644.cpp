#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: ClearTreasureMarkers_02026644
extern "C" ARM void ClearTreasureMarkers_02026644(char* subScreenDisplay) {
    if (((unsigned char*)subScreenDisplay)[0x12] != 0) {
#if defined(jpn)
        subScreenDisplay[0x6cd] = 0;
#else
        subScreenDisplay[0x779] = 0;
#endif
#if defined(jpn)
        subScreenDisplay[0x90e] = 0;
#else
        subScreenDisplay[0x9ba] = 0;
#endif
    }
#if defined(jpn)
    subScreenDisplay[0x6d4] = 0;
#else
    subScreenDisplay[0x780] = 0;
#endif
#if defined(jpn)
    VectorizedMemset(subScreenDisplay + 0x6d8, 0, 0x230);
#else
    VectorizedMemset(subScreenDisplay + 0x784, 0, 0x230);
#endif
}
