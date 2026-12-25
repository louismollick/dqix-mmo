#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

extern SignedAllocatorList gActiveSoundList_0210f3d8;

// USA: InsertActiveSoundSlot_020bc6a8
extern "C" ARM void InsertActiveSoundSlot_020bc6a8(SignedAllocatorHeader* slot) {
    SignedAllocatorHeader* followingSlot = gActiveSoundList_0210f3d8.ElementAfter(NULL);
    if (followingSlot != NULL) {
        do {
            if (*((unsigned char*)slot + 0x3d) < *((unsigned char*)followingSlot + 0x3d)) break;
            followingSlot = gActiveSoundList_0210f3d8.ElementAfter(followingSlot);
        } while (followingSlot != NULL);
    }
    gActiveSoundList_0210f3d8.InsertBefore(followingSlot, slot);
}
