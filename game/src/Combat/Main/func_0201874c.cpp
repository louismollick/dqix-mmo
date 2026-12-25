#include <globaldefs.h>
#include "World/ZoneChest.h"
#include <Graphics/Vector.h>
#include "World/Zone3DTypes.h"

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_;
    unsigned short openDoorMask_4_;
};
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);

// USA: CloseDoor_0201874c
extern "C" ARM void CloseDoor_0201874c(Zone3D* zone, Struct_020134e0::Struct_02018300* door) {
    BMDJEntry_02016874_2* doorEntry = FindDoorEntry_02018b34(zone, door);
    if (!doorEntry) return;
    doorEntry->flags_2_ &= ~1;
    doorEntry->flags_2_ &= ~4;
    for (int i = 0; i < zone->unknown_82c_; i++) {
        BMDJEntry_02016874_2* collisionEntry = (*(BMDJEntry_02016874_2***)(zone->unk_5f0 + 0x234))[i];
        if (collisionEntry->pParent_28_ == doorEntry) {
            collisionEntry->flags_2_ &= ~1;
            break;
        }
    }
    if (door->typeData_2c_.unknown1_0_.unknown_2_4_ & 0x20) {
        Vector3fix slideTarget;
        Vector3fix slideOffset;
        Vector3fixMultiplyScalar(&doorEntry->slideDirection_48_, door->typeData_2c_.unknown1_0_.unknown_40_, &slideOffset);
        Vector3fix_Add(&doorEntry->position_8_, &slideOffset, &slideTarget);
        doorEntry->slideDirection_48_.x = -doorEntry->slideDirection_48_.x;
        doorEntry->slideDirection_48_.y = -doorEntry->slideDirection_48_.y;
        doorEntry->slideDirection_48_.z = -doorEntry->slideDirection_48_.z;
        doorEntry->slideTarget_3c_ = slideTarget;
        doorEntry->slideSpeed_3a_ = 0x266;
    } else {
        if (door->typeData_2c_.unknown1_0_.unknown_2_4_ & 2) doorEntry->unknown_34_ = 128.68f + doorEntry->rotation_6_;
        else doorEntry->unknown_34_ = doorEntry->rotation_6_ - 128.68f;
        doorEntry->unknown_36_ = 0x199;
        doorEntry->alpha_4_0_ = 0x1f;
        doorEntry->flags_2_ |= 0x80;
    }
    door->typeData_2c_.unknown1_0_.unknown_2_4_ &= ~1;
    zone->unk_830[0] = 0xf;
    if (!(door->typeData_2c_.unknown1_0_.unknown_2_4_ & 8)) {
        int doorIndex = GetDoorIndex_02018bc4(zone, door);
        ActiveZone_020fdd44* activeZones = GetActiveZones_02027ca4();
        ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(activeZones, zone->currentZoneID_);
        if (activeZone) activeZone->openDoorMask_4_ &= ~(1 << doorIndex);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
