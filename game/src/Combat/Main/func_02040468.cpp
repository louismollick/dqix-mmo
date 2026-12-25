#include <globaldefs.h>

struct NPCSpriteSlot_0203f008_2 {
    char unknown_0_[0x38];
    int useCount_38_;
};

struct NPCSpriteCache_02040468 {
    unsigned int slotCount_0_;
    int unknown_4_;
    struct NPCSpriteSlot_0203f008_2* pSlots_8_;
};

// USA: GetNPCSpriteSlot_02040468
extern "C" ARM struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex) {
    struct NPCSpriteSlot_0203f008_2* slots = spriteCache->pSlots_8_;
    struct NPCSpriteSlot_0203f008_2* slot;
    if (slots == 0) {
        return 0;
    }
    if (slotIndex < 0 || spriteCache->slotCount_0_ <= (unsigned int)slotIndex) {
        return 0;
    }
    slot = &slots[slotIndex];
    if (slot->useCount_38_ < 0) {
        slot = 0;
    }
    return slot;
}
