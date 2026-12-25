#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

// USA: InsertGroupSoundSlot_020bc658
extern "C" ARM void InsertGroupSoundSlot_020bc658(SignedAllocatorList* slots, SignedAllocatorHeader* slot) {
    SignedAllocatorHeader* followingSlot = slots->ElementAfter(NULL);
    if (followingSlot != NULL) {
        do {
            if (*((unsigned char*)slot + 0x3d) < *((unsigned char*)followingSlot + 0x3d)) break;
            followingSlot = slots->ElementAfter(followingSlot);
        } while (followingSlot != NULL);
    }
    slots->InsertBefore(followingSlot, slot);
    slot->pPrevAllocator = (SignedAllocatorHeader*)slots;
}
