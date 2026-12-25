#include <globaldefs.h>

// USA: GetEffectSlotByObjectIndex_02058658
extern "C" ARM void* GetEffectSlotByObjectIndex_02058658(void* effectManager, int objectIndex) {
    int slotIndex = objectIndex - 0xd0;
    if (slotIndex < 0 || slotIndex >= 0x10) {
        return 0;
    }
    return (char*)effectManager + 0x8 + slotIndex * 0xd4;
}
