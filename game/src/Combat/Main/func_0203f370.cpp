#include <globaldefs.h>
#include "Graphics/itcm/VRAMStaging.h"

struct NPCSpriteCache_02040468;
struct Struct_0203f370_4 {
    char unknown_0_[0x24];
    unsigned int paletteVRAMOffset_24_;
};
extern "C" struct Struct_0203f370_4* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);

struct Struct_0203f370 {
    char unknown_0_[0x10];
    unsigned int* pFrameTextureIndices_10_;
};
extern "C" void* func_0203f1c8(unsigned char* arg0, unsigned int arg1);

struct Struct_0203f2b0_2;
struct Struct_0203f370_2 {
    char unknown_0_[4];
    unsigned short numPieces_4_;
    char unknown_6_[2];
    void* pPieces_8_;
    int dataSize_c_;
    const void* pData_10_;
};
extern "C" struct Struct_0203f370_2* func_0203f354(struct Struct_0203f2b0_2* arg0, unsigned int arg1);

int CancelVRAMStagingOperation(int value);
int StageMemoryToVRAM(VRAMSubregion subregion, const void* data, unsigned int offset,
    unsigned int length, bool highPriority, bool allocateStagingSpace);

struct Struct_0203f370_3 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x28 - 4];
    short slotIndex_28_;
    char unknown_2a_[0x30 - 0x2a];
    int animationIndex_30_;
    int currentFrameIndex_34_;
    char unknown_38_[0x44 - 0x38];
    int displayedAnimationIndex_44_;
    int displayedFrameIndex_48_;
    int textureVRAMOffset_4c_;
    char unknown_50_[0x58 - 0x50];
    short imageStagingTaskID_58_;
};

// USA: UploadNPCSpriteTexture_0203f370
extern "C" ARM void UploadNPCSpriteTexture_0203f370(struct Struct_0203f370_3* sprite) {
    if (sprite->currentFrameIndex_34_ == sprite->displayedFrameIndex_48_ && sprite->animationIndex_30_ == sprite->displayedAnimationIndex_44_) return;

    struct Struct_0203f370_4* slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, sprite->slotIndex_28_);
    if (slot == 0) return;
    if (slot->paletteVRAMOffset_24_ >= 0x1f000) {
        // The texture pieces contain crop coordinates, not image data.
        sprite->displayedAnimationIndex_44_ = sprite->animationIndex_30_;
        sprite->displayedFrameIndex_48_ = sprite->currentFrameIndex_34_;
        return;
    }

    struct Struct_0203f370* animation = (struct Struct_0203f370*)func_0203f1c8((unsigned char*)slot + 0x10, sprite->animationIndex_30_);
    if (animation == 0) return;

    unsigned int textureIndex = animation->pFrameTextureIndices_10_[sprite->currentFrameIndex_34_];
    struct Struct_0203f370_2* texture = func_0203f354((struct Struct_0203f2b0_2*)((char*)slot + 0x10), textureIndex);
    if (texture == 0 || texture->pPieces_8_ == 0 || texture->numPieces_4_ == 0) return;

    CancelVRAMStagingOperation(sprite->imageStagingTaskID_58_);
    sprite->imageStagingTaskID_58_ = StageMemoryToVRAM(VRAMSubregion_TextureImage, texture->pData_10_, sprite->textureVRAMOffset_4c_, texture->dataSize_c_, false, false);
    sprite->displayedAnimationIndex_44_ = sprite->animationIndex_30_;
    sprite->displayedFrameIndex_48_ = sprite->currentFrameIndex_34_;
}
