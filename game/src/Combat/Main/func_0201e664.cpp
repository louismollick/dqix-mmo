#include <globaldefs.h>
#include "World/ZoneFeatures.h"

// USA: GetZoneFeature_0201e664
extern "C" ARM Struct_020134e0::Struct_02018300* GetZoneFeature_0201e664(Struct_020134e0* zoneFeatures, int index) {
    if (index < 0 || zoneFeatures->featureCount_28_ <= index) return NULL;
    return &zoneFeatures->pFeatures_24_[index];
}
