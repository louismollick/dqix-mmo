#include <globaldefs.h>

extern "C" void ClearTreasureMarkers_02026644(char* subScreenDisplay);

// USA: StartTreasureMarkerLoad_02026678
extern "C" ARM void StartTreasureMarkerLoad_02026678(char* subScreenDisplay) {
#if defined(jpn)
    *(unsigned char*)(subScreenDisplay + 0x90c) = 1;
    *(unsigned char*)(subScreenDisplay + 0x90d) = 0;
#else
    *(unsigned char*)(subScreenDisplay + 0x9b8) = 1;
    *(unsigned char*)(subScreenDisplay + 0x9b9) = 0;
#endif
    ClearTreasureMarkers_02026644(subScreenDisplay);
}
