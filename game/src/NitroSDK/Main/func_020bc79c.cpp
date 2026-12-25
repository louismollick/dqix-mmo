#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

extern SignedAllocatorList gActiveSoundList_0210f3d8;
extern SignedAllocatorList gFreeSoundList_0210f3cc;

struct Struct_020bc79c {
    void* pHandle_0_;                  /* 0x0 */
    SignedAllocatorList* pGroup_4_;  /* 0x4 */
    void* pHeapEntry_8_;                      /* 0x8 */
    char unknown_c_[0x2c - 0xc];
    unsigned char state_2c_;          /* 0x2c */
};

// USA: ReleaseSoundSlot_020bc79c
extern "C" ARM void ReleaseSoundSlot_020bc79c(struct Struct_020bc79c* slot) {
    if (slot->pHandle_0_ != NULL) {
        *(void**)slot->pHandle_0_ = NULL;
        slot->pHandle_0_ = NULL;
    }
    SignedAllocatorList* group = slot->pGroup_4_;
    group->Remove((SignedAllocatorHeader*)slot);
    slot->pGroup_4_ = NULL;
    if (slot->pHeapEntry_8_ != NULL) {
        ((SignedAllocatorList*)((char*)group + 0xc))->InsertAtEnd((SignedAllocatorHeader*)slot->pHeapEntry_8_);
        *(void**)((char*)slot->pHeapEntry_8_ + 0xc) = NULL;
        slot->pHeapEntry_8_ = NULL;
    }
    gActiveSoundList_0210f3d8.Remove((SignedAllocatorHeader*)slot);
    gFreeSoundList_0210f3cc.InsertAtEnd((SignedAllocatorHeader*)slot);
    slot->state_2c_ = 0;
}
