#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/ZoneFeatures.h"

struct Struct_0201e634 {
    char unknown_0_[0x24];
    void* pFeatures_24_;
    int featureCount_28_;
    int featureCapacity_2c_;
};

// USA: AllocateZoneFeatures_0201e634
ARM void Struct_020134e0::AllocateZoneFeatures_0201e634(int capacity, SafeAllocator* allocator) {
    struct Struct_0201e634* zoneFeatures = (struct Struct_0201e634*)this;
    zoneFeatures->pFeatures_24_ = allocator->Allocate(capacity * 0x74);
    zoneFeatures->featureCount_28_ = 0;
    zoneFeatures->featureCapacity_2c_ = capacity;
}
