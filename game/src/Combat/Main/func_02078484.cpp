#include <globaldefs.h>

struct EffectParams_02078398_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char unknown_11_3_ : 1;
    unsigned char isLifetimeOverridden_11_4_ : 1;
    unsigned char isKeptAlive_11_5_ : 1;
    unsigned char isWrappedWithShip_11_6_ : 1;
    unsigned char isWrappedWithStarflight_11_7_ : 1;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int unknown_20_; int velocityY_24_; int velocityZ_28_; int unknown_2c_; int positionY_30_;
    int positionZ_34_; int unknown_38_; int rotationY_3c_; int rotationZ_40_;
    int unknown_44_; int scaleY_48_; int scaleZ_4c_;
};

// USA: InitEffectParams_02078484
extern "C" ARM void InitEffectParams_02078484(struct EffectParams_02078398_2* params) {
    params->unknown_0_ = 0;
    params->animationFlags_10_ = 1;
    params->startDelay_12_ = 0;
    params->parentObjectIndex_14_ = -1;
    params->parentBoneIndex_16_ = -1;
    params->lifetime_18_ = -1;
    params->soundEffectIndex_1a_ = -1;
    params->soundEffectTime_1c_ = -0x1000;
    params->unknown_20_ = 0;
    params->velocityY_24_ = 0;
    params->velocityZ_28_ = 0;
    params->unknown_2c_ = 0;
    params->positionY_30_ = 0;
    params->positionZ_34_ = 0;
    params->unknown_38_ = 0;
    params->rotationY_3c_ = 0;
    params->rotationZ_40_ = 0;
    params->unknown_44_ = 0x1000;
    params->scaleY_48_ = 0x1000;
    params->scaleZ_4c_ = 0x1000;
    params->isFixedView_11_0_ = 0;
    params->isViewRelative_11_1_ = 0;
    params->isClipped_11_2_ = 1;
    params->unknown_11_3_ = 0;
    params->isLifetimeOverridden_11_4_ = 0;
    params->isKeptAlive_11_5_ = 0;
    params->isWrappedWithShip_11_6_ = 0;
    params->isWrappedWithStarflight_11_7_ = 0;
}
