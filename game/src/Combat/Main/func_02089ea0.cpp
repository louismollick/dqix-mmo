#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02089ea0 {
    void* pEntries_0_;
    short count_4_;
    short capacity_6_;
};

// USA: AllocatePresetEntries_02089ea0
extern "C" ARM void AllocatePresetEntries_02089ea0(struct Struct_02089ea0* table, SafeAllocator* allocator, int capacity) {
    if (allocator == NULL) return;
    if (capacity < 0) return;
    table->pEntries_0_ = allocator->Allocate(capacity << 6);
    table->count_4_ = 0;
    table->capacity_6_ = capacity;
}
