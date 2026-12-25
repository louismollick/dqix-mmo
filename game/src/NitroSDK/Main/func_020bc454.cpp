#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

struct Struct_020bc084;
extern "C" void DetachSoundHandle_020bc084(struct Struct_020bc084** handle);

struct Struct_020bc2f0_2;
extern "C" void StopSoundSlotNow_020bc6fc(struct Struct_020bc2f0_2* slot);

extern "C" void InsertGroupSoundSlot_020bc658(SignedAllocatorList* slots, SignedAllocatorHeader* slot);
extern "C" SignedAllocatorHeader* AllocateSoundSlot_020bc734(int priority);

struct Struct_020bc454 {
    void* pSlot_0_;
};

struct Struct_0210f824_3 {
    SignedAllocatorList slots_0_;
    char unknown_c_[0x18 - 0xc];
    unsigned int maxSlotCount_18_;
    char unknown_1c_[0x24 - 0x1c];
};
extern struct Struct_0210f824_3 gSoundGroups_0210f824[];

// USA: AllocateGroupSoundSlot_020bc454
extern "C" ARM void* AllocateGroupSoundSlot_020bc454(struct Struct_020bc454* handle, int groupIndex, int priority) {
    struct Struct_0210f824_3* group = &gSoundGroups_0210f824[groupIndex];

    if (handle->pSlot_0_ != NULL) {
        DetachSoundHandle_020bc084((struct Struct_020bc084**)handle);
    }

    if (group->slots_0_.numElements >= group->maxSlotCount_18_) {
        SignedAllocatorHeader* lowestSlot = group->slots_0_.ElementAfter(NULL);
        if (lowestSlot == NULL) {
            return NULL;
        }
        if (priority < *((unsigned char*)lowestSlot + 0x3d)) {
            return NULL;
        }
        StopSoundSlotNow_020bc6fc((struct Struct_020bc2f0_2*)lowestSlot);
    }

    {
        SignedAllocatorHeader* slot = AllocateSoundSlot_020bc734(priority);
        if (slot == NULL) {
            return NULL;
        }
        InsertGroupSoundSlot_020bc658(&group->slots_0_, slot);
        *(void**)slot = handle;
        handle->pSlot_0_ = slot;
        return slot;
    }
}
