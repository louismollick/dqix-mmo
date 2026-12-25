#include <globaldefs.h>
#include "World/ZoneChest.h"

// USA: GetDoorIndex_02018bc4
extern "C" ARM int GetDoorIndex_02018bc4(Zone3D* zone, Struct_020134e0::Struct_02018300* door) {
    Struct_020134e0::Struct_02018300* feature = GetZoneFeature_0201e664((Struct_020134e0*)(((Struct_020134e0*)zone->substruct_6c_)), 0);
    int featureCount = ((Struct_020134e0*)zone->substruct_6c_)->featureCount_28_;
    int doorIndex = 0;
    int i;
    for (i = 0; i < featureCount; i++) {
        if (feature->type_4_ == 2) {
            if (feature == door) return doorIndex;
            doorIndex++;
        }
        feature++;
    }
    return -1;
}
