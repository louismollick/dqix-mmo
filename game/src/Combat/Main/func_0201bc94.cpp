#include <globaldefs.h>

struct Struct_0201bc94_2 {
    unsigned char unknown_0_0_ : 4;
    unsigned char hasMonsterZoneRules_0_4_ : 1;
    unsigned char unknown_0_5_ : 3;
};

struct Struct_0201bc94 {
    unsigned short currentZoneID_0_;
    unsigned short unknown_2_;
    unsigned short zoneGroupId_4_;
    unsigned short unknown_6_;
    Struct_0201bc94_2* pMapListEntry_8_;
};

// USA: CanHideFromMonstersInZone_0201bc94
extern "C" ARM int CanHideFromMonstersInZone_0201bc94(Struct_0201bc94* zone) {
    int isHidingAllowed = 1;
    if (zone->currentZoneID_0_ == 0x2710) {
        isHidingAllowed = 0;
    }
    else if (zone->currentZoneID_0_ == 0x2774) {
        isHidingAllowed = 0;
    }
    else if (zone->zoneGroupId_4_ == 0x170c) {
        isHidingAllowed = 0;
    }
    else if (zone->zoneGroupId_4_ == 0x1901) {
        isHidingAllowed = 0;
    }
    else {
        Struct_0201bc94_2* entryFlags = (Struct_0201bc94_2*)((char*)zone->pMapListEntry_8_ + 0xc);
        if (!entryFlags->hasMonsterZoneRules_0_4_)
            isHidingAllowed = 0;
    }
    return isHidingAllowed;
}
