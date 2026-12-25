#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/ZoneFeatures.h"

struct Struct_0201e25c {
    void* pBMDJPlacements_0_;
    int   bmdjPlacementCount_4_;
    int   bmdjPlacementCapacity_8_;
};

// USA: AllocateBMDJPlacements_0201e25c
ARM void Struct_020134e0::AllocateBMDJPlacements_0201e25c(int capacity, SafeAllocator* allocator) {
    struct Struct_0201e25c* zoneFeatures = (struct Struct_0201e25c*)this;
    zoneFeatures->pBMDJPlacements_0_ = allocator->Allocate(capacity * 0x58);
    zoneFeatures->bmdjPlacementCount_4_ = 0;
    zoneFeatures->bmdjPlacementCapacity_8_ = capacity;
}
