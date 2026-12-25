#include <globaldefs.h>

struct NPCSpriteCache_02040468;
struct NPCSpriteSlot_0203f008_2;
extern "C" struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);

struct Struct_0203f008 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x24];
    short slotIndex_28_;
};

// USA: GetNPCSpriteSlotOfSprite_0203f008
extern "C" ARM struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlotOfSprite_0203f008(struct Struct_0203f008* sprite) {
    if (sprite->pSpriteCache_0_ == NULL) return NULL;
    return GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, sprite->slotIndex_28_);
}
