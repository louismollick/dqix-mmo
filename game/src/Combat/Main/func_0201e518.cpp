#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/ZoneFeatures.h"

struct Struct_0201e518 {
    char  unknown_0_[0x18];
    void* pExits_18_;
    int   exitCount_1c_;
    int   exitCapacity_20_;
};

// USA: AllocateZoneExits_0201e518
ARM void Struct_020134e0::AllocateZoneExits_0201e518(int capacity, SafeAllocator* allocator) {
    struct Struct_0201e518* zoneFeatures = (struct Struct_0201e518*)this;
    zoneFeatures->pExits_18_ = allocator->Allocate(capacity * 0x70);
    zoneFeatures->exitCount_1c_ = 0;
    zoneFeatures->exitCapacity_20_ = capacity;
}
