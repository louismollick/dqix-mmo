#include <globaldefs.h>

extern "C" void ClearTreasureMarkers_02026644(char* subScreenDisplay);

// USA: StartTreasureMarkerLoad_02026678
extern "C" ARM void StartTreasureMarkerLoad_02026678(char* subScreenDisplay) {
    *(unsigned char*)(subScreenDisplay + 0x9b8) = 1;
    *(unsigned char*)(subScreenDisplay + 0x9b9) = 0;
    ClearTreasureMarkers_02026644(subScreenDisplay);
}
