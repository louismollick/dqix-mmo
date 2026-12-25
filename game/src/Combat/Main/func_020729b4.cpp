#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02000c9c_24 { short unknown_0_; int unknown_4_; };
struct Struct_020729b4 {
    void* pEntries_0_;      // 0x0
    short capacity_4_;  // 0x4
    short count_6_;       // 0x6
};

// USA: AllocateStringListEntries_020729b4
extern "C" ARM void AllocateStringListEntries_020729b4(Struct_020729b4* stringList, SafeAllocator* allocator, unsigned int capacity) {
    if (stringList->pEntries_0_ != 0) return;
    stringList->count_6_ = 0;
    stringList->capacity_4_ = (short)capacity;
    stringList->pEntries_0_ = allocator->Allocate(capacity * 8);
    for (unsigned short i = 0; i < capacity; i++) {
        ((short*)stringList->pEntries_0_)[i * 4] = -1;
        *(int*)((char*)stringList->pEntries_0_ + i * 8 + 4) = 0;
    }
}
