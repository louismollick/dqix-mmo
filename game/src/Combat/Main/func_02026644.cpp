#include <globaldefs.h>
#include "NitroSDK/Memory.h"

// USA: ClearTreasureMarkers_02026644
extern "C" ARM void ClearTreasureMarkers_02026644(char* subScreenDisplay) {
    if (((unsigned char*)subScreenDisplay)[0x12] != 0) {
        subScreenDisplay[0x779] = 0;
        subScreenDisplay[0x9ba] = 0;
    }
    subScreenDisplay[0x780] = 0;
    VectorizedMemset(subScreenDisplay + 0x784, 0, 0x230);
}
