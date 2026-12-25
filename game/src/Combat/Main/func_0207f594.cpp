#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct MenuLayoutTextEntryList_0207f12c {
    void* pEntries_0_;   // 0x0
    short count_4_;       // 0x4
    short capacity_6_;     // 0x6
};

// USA: AllocateMenuLayoutTextEntries_0207f594
extern "C" ARM void AllocateMenuLayoutTextEntries_0207f594(struct MenuLayoutTextEntryList_0207f12c* textEntries, SafeAllocator* allocator, int capacity) {
    if (allocator == NULL) return;
    if (capacity <= 0) return;
    textEntries->count_4_ = 0;
    textEntries->capacity_6_ = capacity;
    textEntries->pEntries_0_ = allocator->Allocate(capacity * 0x30);
}
