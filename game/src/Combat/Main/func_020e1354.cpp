#include <globaldefs.h>

// USA: ClearVRAMAreaRange_020e1354
extern "C" ARM void ClearVRAMAreaRange_020e1354(unsigned char* areaRange) {
    *(int*)(areaRange + 0) = 0;
    *(int*)(areaRange + 4) = 0;
    areaRange[8] = 0;
}
