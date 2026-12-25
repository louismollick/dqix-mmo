#include <globaldefs.h>

// USA: GetEffectObjectSlot_ov025_021e8cf0
extern "C" ARM void* GetEffectObjectSlot_ov025_021e8cf0(char* bactResources, int slotIndex) {
    if (slotIndex < 0 || slotIndex >= 0x10) {
        return NULL;
    }
    return bactResources + 0x1dc + slotIndex * 4;
}
