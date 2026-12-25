#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

extern "C" void InsertGroupSoundSlot_020bc658(SignedAllocatorList* slots, SignedAllocatorHeader* slot);
extern "C" void InsertActiveSoundSlot_020bc6a8(SignedAllocatorHeader* slot);

extern SignedAllocatorList gActiveSoundList_0210f3d8;

// USA: SetSoundSlotPriority_020bc870
extern "C" ARM void SetSoundSlotPriority_020bc870(SignedAllocatorHeader* slot, unsigned char priority) {
    SignedAllocatorList* slots = (SignedAllocatorList*)slot->pPrevAllocator;
    if (slots != NULL) {
        slots->Remove(slot);
        slot->pPrevAllocator = NULL;
    }
    gActiveSoundList_0210f3d8.Remove(slot);
    *((unsigned char*)slot + 0x3d) = priority;
    if (slots != NULL) {
        InsertGroupSoundSlot_020bc658(slots, slot);
    }
    InsertActiveSoundSlot_020bc6a8(slot);
}
