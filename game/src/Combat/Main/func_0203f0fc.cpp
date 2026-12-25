#include <globaldefs.h>

struct NPCSpriteCache_02040468;
struct NPCSpriteSlot_0203f008_2;
struct Struct_0203f0fc_2;

extern "C" ARM struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);
extern "C" ARM int FindNPCSpriteDataAnimation_02040184(struct Struct_0203f0fc_2* spriteData, const char* animationName);

struct Struct_0203f0fc {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x24];
    short slotIndex_28_;
};

// USA: FindNPCSpriteAnimation_0203f0fc
extern "C" ARM int FindNPCSpriteAnimation_0203f0fc(struct Struct_0203f0fc* sprite, const char* animationName) {
    struct NPCSpriteSlot_0203f008_2* slot;
    short slotIndex = sprite->slotIndex_28_;
    if (slotIndex < 0) {
        return -1;
    }
    slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, slotIndex);
    if (slot == NULL) {
        return -1;
    }
    return FindNPCSpriteDataAnimation_02040184((struct Struct_0203f0fc_2*)((char*)slot + 0x10), animationName);
}
