#include <globaldefs.h>

struct Struct_0203ef7c {
    int pSpriteCache_0_;
    int positionX_4_;
    int positionY_8_;
    int positionZ_c_;
    int rotationX_10_;
    int rotationY_14_;
    int rotationZ_18_;
    int scaleX_1c_;
    int scaleY_20_;
    int scaleZ_24_;
    short slotIndex_28_;
    short color_2a_;
    short alpha_2c_;
    short polygonId_2e_;
    int animationIndex_30_;
    int currentFrameIndex_34_;
    int frameStartTimestamp_38_;
    int currentFrameDuration_3c_;
    float animationSpeed_40_;
    int displayedAnimationIndex_44_;
    int displayedFrameIndex_48_;
    int textureVRAMOffset_4c_;
    int flags_50_;
    int viewAngle_54_;
    short imageStagingTaskID_58_;
    short paletteStagingTaskID_5a_;
};

// USA: SetNPCSpriteDefaults_0203ef7c
extern "C" ARM void SetNPCSpriteDefaults_0203ef7c(struct Struct_0203ef7c* sprite) {
    sprite->pSpriteCache_0_ = 0;
    sprite->slotIndex_28_ = -1;
    sprite->positionX_4_ = 0;
    sprite->positionY_8_ = 0;
    sprite->positionZ_c_ = 0;
    sprite->rotationX_10_ = 0;
    sprite->rotationY_14_ = 0;
    sprite->rotationZ_18_ = 0;
    sprite->scaleX_1c_ = 0x1000;
    sprite->scaleY_20_ = 0x1000;
    sprite->scaleZ_24_ = 0x1000;
    sprite->color_2a_ = 0x7fff;
    sprite->alpha_2c_ = 0x1f;
    sprite->polygonId_2e_ = 0x3d;
    sprite->animationIndex_30_ = 0;
    sprite->currentFrameIndex_34_ = 0;
    sprite->frameStartTimestamp_38_ = 0;
    sprite->currentFrameDuration_3c_ = 0;
    sprite->animationSpeed_40_ = 1.0f;
    sprite->textureVRAMOffset_4c_ = 0;
    sprite->displayedAnimationIndex_44_ = -1;
    sprite->displayedFrameIndex_48_ = -1;
    sprite->flags_50_ = 0;
    sprite->viewAngle_54_ = 0;
    sprite->imageStagingTaskID_58_ = -1;
    sprite->paletteStagingTaskID_5a_ = -1;
}
