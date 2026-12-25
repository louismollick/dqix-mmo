#include <globaldefs.h>

class AllocatorUnion;
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_0209cb74 {
    int* pEntries_0_;
    unsigned char count_4_;
    unsigned char capacity_5_;
};

// USA: AllocateZoneMusicOverrides_0209ccec
extern "C" ARM void AllocateZoneMusicOverrides_0209ccec(struct Struct_0209cb74* overrides, int capacity) {
    if (capacity <= 0) return;
    overrides->pEntries_0_ = (int*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, capacity << 2);
    overrides->capacity_5_ = capacity;
    overrides->count_4_ = 0;
}
