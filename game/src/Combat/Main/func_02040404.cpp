#include <globaldefs.h>
#include "std_library_functions.h"

struct NPCSpriteSlot_02040404 {
    char unknown_0_[0x38];
    int useCount_38_;
};

struct NPCSpriteCache_0204027c_2 {
    unsigned int slotCount_0_;
    int unknown_4_;
    struct NPCSpriteSlot_02040404* pSlots_8_;
};

// USA: FindNPCSpriteSlotByName_02040404
extern "C" ARM int FindNPCSpriteSlotByName_02040404(struct NPCSpriteCache_0204027c_2* spriteCache, const char* name) {
    unsigned int i;
    struct NPCSpriteSlot_02040404* slots = spriteCache->pSlots_8_;
    if (slots == NULL) {
        return -1;
    }
    for (i = 0; i < spriteCache->slotCount_0_; i++) {
        if (slots[i].useCount_38_ < 0) {
            continue;
        }
        if (strcmp((char*)&slots[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
