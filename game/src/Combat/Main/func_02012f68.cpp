#include <globaldefs.h>

extern signed char data_020e6ddc;

// USA: GetFieldIndex_02012f68
extern "C" ARM int GetFieldIndex_02012f68(int zoneId) {
    zoneId += -20000;
    if (zoneId < 0) return -1;
    if (zoneId >= 0x3c && zoneId <= 0x3f) {
        zoneId = (&data_020e6ddc)[zoneId - 0x3c];
    }
    if (zoneId >= 0x3c) return -1;
    return zoneId;
}
