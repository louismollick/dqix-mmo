#include <globaldefs.h>
#include "NitroSDK/Cache.h"

struct NPCSpriteSlot_0203f008_2;
struct NPCSpriteCache_02040468;
extern "C" struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);

extern "C" void* func_0203f1c8(unsigned char* arg0, unsigned int arg1);

struct Struct_0203f2b0 {
    char unknown_0_[0x10];
    unsigned int* pFrameTextureIndices_10_;
};

struct Struct_0203f2b0_2;
struct Struct_0203f2b0_3 {
    char unknown_0_[8];
    unsigned int size_8_;
    void* pData_c_;
};
struct Struct_0203f2b0_4 {
    char unknown_0_[4];
    unsigned short numPieces_4_;
    char unknown_6_[2];
    struct Struct_0203f2b0_3* pPieces_8_;
};
extern "C" struct Struct_0203f2b0_4* func_0203f354(struct Struct_0203f2b0_2* arg0, unsigned int arg1);

struct Struct_0203f2b0_5 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x28 - 4];
    short slotIndex_28_;
    char unknown_2a_[0x30 - 0x2a];
    int animationIndex_30_;
    int currentFrameIndex_34_;
    char unknown_38_[0x44 - 0x38];
    int displayedAnimationIndex_44_;
    int displayedFrameIndex_48_;
};

// USA: FlushNPCSpriteTexture_0203f2b0
extern "C" ARM void FlushNPCSpriteTexture_0203f2b0(struct Struct_0203f2b0_5* sprite) {
    int slotIndex = sprite->slotIndex_28_;
    if (slotIndex < 0) return;
    if (sprite->currentFrameIndex_34_ == sprite->displayedFrameIndex_48_ && sprite->animationIndex_30_ == sprite->displayedAnimationIndex_44_) return;

    struct NPCSpriteSlot_0203f008_2* slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, slotIndex);
    if (slot == 0) return;

    struct Struct_0203f2b0* animation = (struct Struct_0203f2b0*)func_0203f1c8((unsigned char*)slot + 0x10, sprite->animationIndex_30_);
    if (animation == 0) return;

    unsigned int textureIndex = animation->pFrameTextureIndices_10_[sprite->currentFrameIndex_34_];
    struct Struct_0203f2b0_4* texture = func_0203f354((struct Struct_0203f2b0_2*)((char*)slot + 0x10), textureIndex);
    if (texture == 0 || texture->pPieces_8_ == 0) return;

    struct Struct_0203f2b0_3* piece = texture->pPieces_8_;
    int i;
    for (i = 0; i < texture->numPieces_4_; i++, piece++) {
        CleanInvalidateCacheRange((const void*)(piece->pData_c_), piece->size_8_);
    }
}
