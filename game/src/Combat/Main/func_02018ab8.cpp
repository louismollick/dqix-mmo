#include <globaldefs.h>
#include "World/ZoneChest.h"

extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char*, unsigned int);

// USA: MarkDoorEntries_02018ab8
extern "C" ARM void MarkDoorEntries_02018ab8(Zone3D* zone) {
    Struct_020134e0::Struct_02018300* door;
    BMDJEntry_02016874_2* doorEntry;
    int var2;

    door = (Struct_020134e0::Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&zone->substruct_6c_, 2);
    while (door != NULL) {
        doorEntry = FindDoorEntry_02018b34(zone, door);
        var2 = (door->typeData_2c_.unknown1_0_.unknown_2_4_ & 0x80) != 0;
        if (doorEntry != NULL) {
            doorEntry->flags_2_ |= 0x8;
            if (var2) doorEntry->flags_2_ |= 0x10;
        }
        door = door->pNext_70_;
    }
}
