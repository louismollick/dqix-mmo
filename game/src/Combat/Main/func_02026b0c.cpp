#include <globaldefs.h>

#include "Resource/GameResources.h"

struct Struct_02026b0c {
    short unknown_0_;
    char unknown_2_[24];
};

struct Struct_0201f8d0_2 {
    #if defined(jpn)
    char unknown_0_[0x6ce];
#else
    char unknown1_0_[0x77a];
#endif
    unsigned char treasureZoneCount_77a_;
    unsigned char unknown_77b_;
    Struct_02026b0c* pTreasureZones_77c_;
};

// USA: AllocateTreasureZones_02026b0c
extern "C" ARM void AllocateTreasureZones_02026b0c(struct Struct_0201f8d0_2* subScreenDisplay, int treasureZoneCount) {
    GameResources* gameResources = GetGameResources();
    SafeAllocator* allocator = &gameResources->allocator_array_38[12];
    subScreenDisplay->treasureZoneCount_77a_ = treasureZoneCount;
    subScreenDisplay->pTreasureZones_77c_ = static_cast<Struct_02026b0c*>(allocator->Allocate((treasureZoneCount & 0xff) * sizeof(Struct_02026b0c)));
}
