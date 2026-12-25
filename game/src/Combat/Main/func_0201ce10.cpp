#include <globaldefs.h>
#include "World/ZoneFeatures.h"

struct Struct_0201ce10 {
    int unknown_0_;
    int unknown_4_[6];
    int destinationZoneId_1c_;
    int unknown_20_[12];
    short arrivalFacing_50_;
    short angle_52_;
    int maxDistanceSq_54_;
    int centerX_58_;
    int centerY_5c_;
    int centerZ_60_;
    int unknown_64_;
    int unknown_68_;
    int unknown_6c_;
};

// USA: InitZoneExit_0201ce10
ARM void Struct_020134e0::Struct_0201cb60_3::InitZoneExit_0201ce10() {
    struct Struct_0201ce10* zoneExit = (struct Struct_0201ce10*)this;
    zoneExit->unknown_0_ = 0;
    zoneExit->destinationZoneId_1c_ = -1;
    zoneExit->arrivalFacing_50_ = 0;
    zoneExit->angle_52_ = 0;
    zoneExit->maxDistanceSq_54_ = 0;
    zoneExit->unknown_64_ = 0;
    zoneExit->unknown_68_ = 0;
    zoneExit->centerX_58_ = 0;
    zoneExit->centerY_5c_ = 0;
    zoneExit->centerZ_60_ = 0;
    zoneExit->unknown_20_[0] = 0;
    zoneExit->unknown_20_[1] = 0;
    zoneExit->unknown_20_[2] = 0;
    zoneExit->unknown_20_[3] = 0;
    zoneExit->unknown_20_[4] = 0;
    zoneExit->unknown_20_[5] = 0;
    zoneExit->unknown_20_[6] = 0;
    zoneExit->unknown_20_[7] = 0;
    zoneExit->unknown_20_[8] = 0;
    zoneExit->unknown_20_[9] = 0;
    zoneExit->unknown_20_[10] = 0;
    zoneExit->unknown_20_[11] = 0;
    zoneExit->unknown_6c_ = -1;
}
