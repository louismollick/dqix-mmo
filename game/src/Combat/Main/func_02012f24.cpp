#include <globaldefs.h>

extern short gZoneFieldZoneIds_020e6dc2;
extern signed char data_020e6dc0;

// USA: FindZoneFieldIndex_02012f24
extern "C" ARM int FindZoneFieldIndex_02012f24(int zoneId) {
    short* var0 = &gZoneFieldZoneIds_020e6dc2;
    signed char* var1 = &data_020e6dc0;
    unsigned int i;
    for (i = 0; i < 1; i++, var0++, var1++) {
        if (*var0 == zoneId) return *var1;
    }
    return -1;
}
