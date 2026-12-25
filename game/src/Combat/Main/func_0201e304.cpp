#include <globaldefs.h>
#include "World/ZoneFeatures.h"
#include "std_library_functions.h"

// USA: AppendBMDJPlacement_0201e304
ARM void Struct_020134e0::AppendBMDJPlacement_0201e304(const Struct_020146fc& placement) {
    if (bmdjPlacementCount_4_ >= bmdjPlacementCapacity_8_) return;
    Struct_020146fc& slot = pBMDJPlacements_0_[bmdjPlacementCount_4_];
    slot.id_0_ = placement.id_0_;
    slot.unknown_4_ = placement.unknown_4_;
    COPY_ARRAY(slot.fileName_10_, placement.fileName_10_);
    COPY_ARRAY(slot.unknown_20_, placement.unknown_20_);
    COPY_ARRAY(slot.unknown_30_, placement.unknown_30_);
    COPY_ARRAY(slot.unknown_40_, placement.unknown_40_);
    bmdjPlacementCount_4_++;
}
