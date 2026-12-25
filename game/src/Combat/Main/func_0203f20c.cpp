#include <globaldefs.h>

struct NPCSpriteCache_02040468;
struct NPCSpriteSlot_0203f008_2;
extern "C" struct NPCSpriteSlot_0203f008_2* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468*, int);
extern "C" void* func_0203f1c8(unsigned char*, unsigned int);

extern int data_02114e50;

struct Struct_0203f20c {
    char unknown_0_[0x8];
    int* pNextFrameIndices_8_;
    unsigned int* pFrameDurations_c_;
};

struct Struct_0203c818_3 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x28 - 4];
    short slotIndex_28_;
    char unknown_2a_[0x30 - 0x2a];
    int animationIndex_30_;
    int currentFrameIndex_34_;
    int frameStartTimestamp_38_;
    unsigned int currentFrameDuration_3c_;
    float animationSpeed_40_;
    int displayedAnimationIndex_44_;
    int displayedFrameIndex_48_;
};

// USA: AdvanceNPCSpriteAnimation_0203f20c
extern "C" ARM void AdvanceNPCSpriteAnimation_0203f20c(struct Struct_0203c818_3* sprite) {
    int slotIndex;
    struct NPCSpriteSlot_0203f008_2* slot;
    struct Struct_0203f20c* animation;

    slotIndex = sprite->slotIndex_28_;
    if (slotIndex < 0) {
        return;
    }
    slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, slotIndex);
    if (slot == 0) {
        return;
    }
    animation = (struct Struct_0203f20c*)func_0203f1c8((unsigned char*)slot + 0x10, sprite->animationIndex_30_);
    if (animation == 0) {
        return;
    }
    if ((unsigned int)(data_02114e50 - sprite->frameStartTimestamp_38_) <= (unsigned int)sprite->currentFrameDuration_3c_) {
        return;
    }
    sprite->displayedAnimationIndex_44_ = sprite->animationIndex_30_;
    sprite->displayedFrameIndex_48_ = sprite->currentFrameIndex_34_;
    sprite->currentFrameIndex_34_ = animation->pNextFrameIndices_8_[sprite->currentFrameIndex_34_];
    sprite->frameStartTimestamp_38_ = data_02114e50;
    sprite->currentFrameDuration_3c_ = (unsigned int)((float)animation->pFrameDurations_c_[sprite->currentFrameIndex_34_] / sprite->animationSpeed_40_);
}
