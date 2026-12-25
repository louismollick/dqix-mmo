#include <globaldefs.h>
#include "World/ZoneFeatures.h"

// USA: GetZoneExit_0201e548
extern "C" ARM void* GetZoneExit_0201e548(Struct_020134e0* zoneFeatures, int index) {
    if (index < 0 || zoneFeatures->exitCount_1c_ <= index) {
        return NULL;
    }
    return &zoneFeatures->pExits_18_[index];
}
