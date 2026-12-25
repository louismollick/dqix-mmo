#include <globaldefs.h>
#include "NitroSDK/Memory/HMRFAllocator.h"

extern "C" void InitializeAllocationList_020bdbe0(SignedAllocatorList* allocationList);

struct Struct_020bdc24 {
    HMRFAllocator* pAllocator_0_;
    SignedAllocatorList allocationLists_4_;
};

// USA: AddSoundHeapAllocationList_020bdc24
extern "C" ARM int AddSoundHeapAllocationList_020bdc24(void* heap) {
    struct Struct_020bdc24* soundHeap = (struct Struct_020bdc24*)heap;
    void* allocationList = soundHeap->pAllocator_0_->Allocate(0x14, 4);
    if (allocationList == NULL) return 0;
    InitializeAllocationList_020bdbe0((SignedAllocatorList*)allocationList);
    soundHeap->allocationLists_4_.InsertAtEnd((SignedAllocatorHeader*)allocationList);
    return 1;
}
