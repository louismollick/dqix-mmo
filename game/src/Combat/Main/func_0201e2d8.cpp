#include <globaldefs.h>
#include "World/ZoneFeatures.h"

// USA: GetBMDJPlacement_0201e2d8
ARM Struct_020134e0::Struct_020146fc* Struct_020134e0::GetBMDJPlacement_0201e2d8(int index) {
    if (index < 0 || bmdjPlacementCount_4_ <= index) {
        return NULL;
    }
    return &pBMDJPlacements_0_[index];
}
