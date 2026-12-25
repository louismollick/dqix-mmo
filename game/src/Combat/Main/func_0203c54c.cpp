#include <globaldefs.h>

extern "C" void ClearSpriteTextSlot_0203be8c(char* slot);

// USA: ReleaseSpriteTextSlots_0203c54c
extern "C" ARM void ReleaseSpriteTextSlots_0203c54c(char* spriteTextManager, short* slotIndices) {
    short slotIndex = *slotIndices;
    int refCount;
    char* slot;
    if (slotIndex < 0) return;
    slot = spriteTextManager + 4 + slotIndex * 0x28;
    *slotIndices = -1;
    refCount = ((unsigned char*)slot)[0x24];
    if (refCount == 0) return;
    refCount = refCount - 1;
    ((unsigned char*)slot)[0x24] = refCount;
    if ((refCount & 0xff) != 0) return;
    ClearSpriteTextSlot_0203be8c(slot);
    *(unsigned short*)(spriteTextManager + 0x512) -= 1;
}
