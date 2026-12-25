#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_0208d550_2 {
    void* pEntries_0_;      /* 0x00 */
    short count_4_;        /* 0x04 */
    short capacity_6_;     /* 0x06 */
};

// USA: AllocateQuestMessages_0208d8ec
extern "C" ARM void AllocateQuestMessages_0208d8ec(struct Struct_0208d550_2* questMessages, SafeAllocator* allocator, int capacity) {
    if (allocator == NULL) return;
    if (capacity <= 0) return;
    questMessages->count_4_ = 0;
    questMessages->capacity_6_ = capacity;
    questMessages->pEntries_0_ = allocator->Allocate(capacity * 0x18);
}
