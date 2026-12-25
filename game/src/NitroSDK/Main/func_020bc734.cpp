#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

struct Struct_020bc2f0_2;
extern "C" void StopSoundSlotNow_020bc6fc(struct Struct_020bc2f0_2* slot);
extern "C" void InsertActiveSoundSlot_020bc6a8(SignedAllocatorHeader* slot);

extern SignedAllocatorList gFreeSoundList_0210f3cc;
extern SignedAllocatorList gActiveSoundList_0210f3d8;

// USA: AllocateSoundSlot_020bc734
extern "C" ARM SignedAllocatorHeader* AllocateSoundSlot_020bc734(int priority) {
    SignedAllocatorHeader* slot = gFreeSoundList_0210f3cc.ElementAfter(NULL);
    if (slot == NULL) {
        slot = gActiveSoundList_0210f3d8.ElementAfter(NULL);
        if (priority < *((unsigned char*)slot + 0x3d)) {
            return NULL;
        }
        StopSoundSlotNow_020bc6fc((struct Struct_020bc2f0_2*)slot);
    }
    gFreeSoundList_0210f3cc.Remove(slot);
    *((unsigned char*)slot + 0x3d) = priority;
    InsertActiveSoundSlot_020bc6a8(slot);
    return slot;
}
