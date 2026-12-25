#include <globaldefs.h>
#include "World/ZoneFeatures.h"
#include "std_library_functions.h"

// USA: AppendZoneExit_0201e574
ARM void Struct_020134e0::AppendZoneExit_0201e574(const Struct_0201cb60_3& zoneExit) {
    Struct_0201cb60_3* slot;
    if (exitCount_1c_ >= exitCapacity_20_) return;
    slot = &pExits_18_[exitCount_1c_];
    slot->unknown_0_ = zoneExit.unknown_0_;
    COPY_ARRAY(slot->corners_4_, zoneExit.corners_4_);
    slot->destinationZoneId_1c_ = zoneExit.destinationZoneId_1c_;
    COPY_ARRAY(slot->unknown_20_, zoneExit.unknown_20_);
    slot->arrivalFacing_50_ = zoneExit.arrivalFacing_50_;
    slot->angle_52_ = zoneExit.angle_52_;
    slot->maxDistanceSq_54_ = zoneExit.maxDistanceSq_54_;
    COPY_ARRAY(slot->center_58_, zoneExit.center_58_);
    COPY_ARRAY(slot->unknown_64_, zoneExit.unknown_64_);
    slot->unknown_6c_ = zoneExit.unknown_6c_;
    exitCount_1c_++;
}
