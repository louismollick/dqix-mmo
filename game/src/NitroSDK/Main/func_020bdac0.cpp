#include <globaldefs.h>
#include "NitroSDK/Memory/HMRFAllocator.h"

extern "C" int AddSoundHeapAllocationList_020bdc24(void* heap);

struct Struct_0203a974_2 {
    HMRFAllocator* pAllocator_0_;   /* 0x00 */
    SignedAllocatorList allocationLists_4_;   /* 0x04 */
};

// USA: SaveSoundHeapState_020bdac0
extern "C" ARM int SaveSoundHeapState_020bdac0(struct Struct_0203a974_2* heap) {
    if (!heap->pAllocator_0_->SaveCurrentState(heap->allocationLists_4_.numElements)) return -1;
    if (AddSoundHeapAllocationList_020bdc24(heap)) return heap->allocationLists_4_.numElements - 1;
    heap->pAllocator_0_->RestoreState(0);
    return -1;
}
