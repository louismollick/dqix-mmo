#include <globaldefs.h>

struct NPCSpriteCache_02040468;

struct NPCSpriteSlot_0203f138_3 {
    char unknown_0_[0x28];
    int animationCount_28_;
};

struct NPCSpriteAnimation_0203f138 {
    char unknown_0_[0xc];
    unsigned int* pFrameDurations_c_;
};

extern "C" struct NPCSpriteSlot_0203f138_3* GetNPCSpriteSlot_02040468(struct NPCSpriteCache_02040468* spriteCache, int slotIndex);
extern "C" void* func_0203f1c8(unsigned char* arg0, unsigned int arg1);
extern int data_02114e50;

struct NPCSprite_0203f138_2 {
    struct NPCSpriteCache_02040468* pSpriteCache_0_;
    char unknown_4_[0x28 - 4];
    short slotIndex_28_;
    char unknown_2a_[0x30 - 0x2a];
    int animationIndex_30_;
    int currentFrameIndex_34_;
    int frameStartTimestamp_38_;
    unsigned int currentFrameDuration_3c_;
};

// USA: SetNPCSpriteAnimation_0203f138
extern "C" ARM void SetNPCSpriteAnimation_0203f138(struct NPCSprite_0203f138_2* sprite, int animationIndex) {
    struct NPCSpriteSlot_0203f138_3* slot;
    struct NPCSpriteAnimation_0203f138* animation;

    if (sprite->slotIndex_28_ < 0) {
        return;
    }
    slot = GetNPCSpriteSlot_02040468(sprite->pSpriteCache_0_, sprite->slotIndex_28_);
    if (slot == 0 || slot->animationCount_28_ == 0) {
        return;
    }
    if (animationIndex < 0) {
        return;
    }
    if ((unsigned int)slot->animationCount_28_ <= (unsigned int)animationIndex) {
        return;
    }
    if (sprite->animationIndex_30_ == animationIndex) {
        return;
    }
    animation = (struct NPCSpriteAnimation_0203f138*)func_0203f1c8((unsigned char*)slot + 0x10, animationIndex);
    if (animation == 0) {
        return;
    }
    sprite->currentFrameIndex_34_ = 0;
    sprite->animationIndex_30_ = animationIndex;
    sprite->frameStartTimestamp_38_ = data_02114e50;
    sprite->currentFrameDuration_3c_ = animation->pFrameDurations_c_[sprite->currentFrameIndex_34_];
}
