#include <globaldefs.h>

struct SpriteTextSlot_0203c6b8 {
    char unknown_0_[0x24];
    unsigned char refCount_24_;
    char unknown_25_[3];
};

struct SpriteTextManager_0203c108 {
    int unknown_0_;
    struct SpriteTextSlot_0203c6b8 slots_4_[32];
    char unknown_504_[0xE];
    unsigned short usedSlotCount_512_;
};

// USA: RetainSpriteTextSlot_0203c6b8
extern "C" ARM void RetainSpriteTextSlot_0203c6b8(struct SpriteTextManager_0203c108* spriteTextManager, short slotIndex) {
    struct SpriteTextSlot_0203c6b8* slot;
    unsigned char refCount;
    if (slotIndex < 0) {
        return;
    }
    slot = &spriteTextManager->slots_4_[slotIndex];
    refCount = slot->refCount_24_;
    if (refCount == 0) {
        slot->refCount_24_ = 1;
        spriteTextManager->usedSlotCount_512_++;
    } else {
        slot->refCount_24_ = refCount + 1;
    }
}
