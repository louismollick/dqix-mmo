#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/SignedAllocator.h"
#include "World/Object3D.h"

extern "C" int rand(void);

struct Struct_020546c8;
extern "C" void* GetBeffParticleSettings_02055108(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleColorKeys_02055120(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffLaunchKeys_020550d8(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleScaleKeys_02055138(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleAngleKeys_02055150(struct Struct_020546c8* beffResource);

struct Struct_020546c8 {
    SafeAllocator* unknown_0_;
    void* pBeffFile_4_;
    SignedAllocatorList sizeScaleKeyLists_8_[3];
    SignedAllocatorList directionAngleKeyLists_2c_[3];
    SignedAllocatorList offsetKeyLists_50_[3];
    SignedAllocatorList spawnRateKeyList_74_;
    SignedAllocatorList launchValueKeyLists_80_[3];
    SignedAllocatorList baseDirectionKeyList_a4_;
    SignedAllocatorList colorKeyLists_b0_[2];
    SignedAllocatorList scaleKeyLists_c8_[2];
    SignedAllocatorList angleKeyList_e0_;
    SignedAllocatorList sizeKeyLists_ec_[4];
    SignedAllocatorList keyframes_11c_;
};

struct Struct_02058d40_11 {
    unsigned char baseLifetime_0_;
    unsigned char lifetimeRandomPercent_1_;
    unsigned char unknown_2_;
    unsigned char isEndedByAnimation_3_;
    unsigned char isAnimationLooped_4_;
    unsigned char unknown_5_;
    unsigned char isAngleStepNegatedRandomly_6_;
};

struct Struct_02058d40 {
    void* unknown_0_[2];
    unsigned char keyCounts_8_[2];
};

struct Struct_02058d40_2 {
    char unknown_0_[0x17];
    unsigned char speedRandomPercent_17_;
};

struct Struct_02058d40_3 {
    short baseAngle_0_;
    unsigned char randomPercent_2_;
    char unknown_3_;
    void* unknown_4_;
    unsigned char keyCount_8_;
};

struct Struct_02058d40_4 {
    unsigned int frame_0_;
    unsigned int value_4_;
};
struct Struct_02058d40_5 {
    Struct_02058d40_4* pKey_0_;
};

struct Struct_02058d40_6 {
    unsigned int frame_0_;
    float x_4_;
    float y_8_;
    float randomPercent_c_;
};
struct Struct_02058d40_7 {
    Struct_02058d40_6* pKey_0_;
};

struct Struct_02058d40_8 {
    int frame_0_;
    float angle_4_;
    float randomPercent_8_;
};
struct Struct_02058d40_9 {
    Struct_02058d40_8* pKey_0_;
};

struct Struct_02058d40_10 {
    char unknown_0_[0x4];
    int age_4_;
    int lifetime_8_;
    unsigned char isEndedByAnimation_c_;
    char unknown_d_[0x28 - 0xd];
    Struct_020546c8* pBeffResource_28_;
    char unknown_2c_[0x30 - 0x2c];
    float lifetimeScale_30_;
    float redStep_34_;
    float greenStep_38_;
    float blueStep_3c_;
    float alphaStep_40_;
    float scaleXStep_44_;
    float scaleYStep_48_;
    float angleStep_4c_;
    float spawnScaleX_50_;
    float spawnScaleY_54_;
    float targetScaleX_58_;
    float targetScaleY_5c_;
    float keyAngle_60_;
    unsigned short colorKeyIndex_64_;
    unsigned short alphaKeyIndex_66_;
    unsigned short scaleKeyIndex_68_;
    unsigned short angleKeyIndex_6a_;
    char unknown_6c_[0x78 - 0x6c];
    float speed_78_;
    Object3D object_7c_;
    unsigned int unknown_128_;
    float red_12c_;
    float green_130_;
    float blue_134_;
    float alpha_138_;
    float scaleX_13c_;
    float scaleY_140_;
    float angle_144_;
};

// USA: InitBeffParticle_02058d40
extern "C" ARM void InitBeffParticle_02058d40(struct Struct_02058d40_10* particle, struct Struct_020546c8* beffResource, Object3D* emitterModel, unsigned int emitterAge) {
    particle->pBeffResource_28_ = beffResource;
    particle->object_7c_.Initialize();
    emitterModel->ShallowCloneTo(&particle->object_7c_);
    particle->object_7c_.SetFlag16();

    struct Struct_02058d40_11* settings = (struct Struct_02058d40_11*)GetBeffParticleSettings_02055108(particle->pBeffResource_28_);
    if (settings->isEndedByAnimation_3_ != 0) {
        particle->isEndedByAnimation_c_ = 1;
    } else {
        unsigned char baseLifetime = settings->baseLifetime_0_;
        int random = rand();
        float baseLifetimeFloat = (float)baseLifetime;
        unsigned char lifetimeRandomPercent = settings->lifetimeRandomPercent_1_;
        int lifetimeReduction = random % lifetimeRandomPercent;
        float lifetimeFactor = (float)(-lifetimeReduction) / 100.0f;
        particle->lifetime_8_ = baseLifetime + (int)(baseLifetimeFloat * lifetimeFactor);
        particle->age_4_ = 0;
        particle->lifetimeScale_30_ = (float)(unsigned int)particle->lifetime_8_ / (float)settings->baseLifetime_0_;
    }

    struct Struct_02058d40* colorKeys = (struct Struct_02058d40*)GetBeffParticleColorKeys_02055120(particle->pBeffResource_28_);
    struct Struct_02058d40_5* colorNode = (struct Struct_02058d40_5*)particle->pBeffResource_28_->colorKeyLists_b0_[0].ElementAfter(NULL);
    particle->red_12c_ = (float)(colorNode->pKey_0_->value_4_ & 0x1f);
    particle->green_130_ = (float)((colorNode->pKey_0_->value_4_ & 0x3e0) >> 5);
    particle->blue_134_ = (float)((colorNode->pKey_0_->value_4_ & 0x7c00) >> 0xa);

    if (colorKeys->keyCounts_8_[0] > 1) {
        particle->colorKeyIndex_64_ = 1;
        struct Struct_02058d40_5* nextColorNode = (struct Struct_02058d40_5*)particle->pBeffResource_28_->colorKeyLists_b0_[0].GetNthElement(1);
        if (nextColorNode != NULL) {
            unsigned int nextGreen = (nextColorNode->pKey_0_->value_4_ & 0x3e0) >> 5;
            unsigned int nextBlue = (nextColorNode->pKey_0_->value_4_ & 0x7c00) >> 0xa;
            unsigned int nextRed = nextColorNode->pKey_0_->value_4_ & 0x1f;
            particle->redStep_34_ = ((float)nextRed - particle->red_12c_) /
                             (float)((int)nextColorNode->pKey_0_->frame_0_ - (int)colorNode->pKey_0_->frame_0_);
            particle->greenStep_38_ = ((float)nextGreen - particle->green_130_) /
                             (float)((int)nextColorNode->pKey_0_->frame_0_ - (int)colorNode->pKey_0_->frame_0_);
            particle->blueStep_3c_ = ((float)nextBlue - particle->blue_134_) /
                             (float)((int)nextColorNode->pKey_0_->frame_0_ - (int)colorNode->pKey_0_->frame_0_);
        }
    }

    struct Struct_02058d40_5* alphaNode = (struct Struct_02058d40_5*)particle->pBeffResource_28_->colorKeyLists_b0_[1].ElementAfter(NULL);
    particle->alpha_138_ = (float)alphaNode->pKey_0_->value_4_;

    if (colorKeys->keyCounts_8_[1] > 1) {
        particle->alphaKeyIndex_66_ = 1;
        struct Struct_02058d40_5* nextAlphaNode = (struct Struct_02058d40_5*)particle->pBeffResource_28_->colorKeyLists_b0_[1].GetNthElement(1);
        if (nextAlphaNode != NULL) {
            float alphaKeyFrame = (float)alphaNode->pKey_0_->frame_0_ * particle->lifetimeScale_30_;
            float nextAlphaKeyFrame = (float)nextAlphaNode->pKey_0_->frame_0_ * particle->lifetimeScale_30_;
            float alphaDifference = (float)((int)nextAlphaNode->pKey_0_->value_4_ - (int)alphaNode->pKey_0_->value_4_);
            particle->alphaStep_40_ = alphaDifference / (nextAlphaKeyFrame - alphaKeyFrame);
        }
    }

    struct Struct_02058d40* scaleKeys = (struct Struct_02058d40*)GetBeffParticleScaleKeys_02055138(particle->pBeffResource_28_);
    struct Struct_02058d40_7* spawnScaleNode = (struct Struct_02058d40_7*)particle->pBeffResource_28_->scaleKeyLists_c8_[0].ElementAfter(NULL);
    struct Struct_02058d40_7* previousSpawnScaleNode = NULL;
    if (spawnScaleNode != NULL) {
        unsigned int nodeIndex = 0;
        int keyIndex = 0;
        goto checkCurveC8Count;
        for (;;) {
            if (spawnScaleNode->pKey_0_->frame_0_ >= emitterAge) break;
            nodeIndex = nodeIndex + 1;
            previousSpawnScaleNode = spawnScaleNode;
            spawnScaleNode = (struct Struct_02058d40_7*)particle->pBeffResource_28_->scaleKeyLists_c8_[0].GetNthElement((unsigned short)nodeIndex);
            if (spawnScaleNode == NULL) break;
            keyIndex = keyIndex + 1;
        checkCurveC8Count:
            if (keyIndex >= scaleKeys->keyCounts_8_[0]) break;
        }

        float previousScaleX, previousScaleY, nextScaleX, nextScaleY;
        if (spawnScaleNode != NULL) {
            if (previousSpawnScaleNode != NULL) {
                Struct_02058d40_6* previousKey = previousSpawnScaleNode->pKey_0_;
                previousScaleX = previousKey->x_4_;
                previousScaleY = previousKey->y_8_;
                int previousRandom = rand();
                int previousRandomPercent = (int)previousKey->randomPercent_c_;
                int previousPercentOffset = (int)previousKey->randomPercent_c_;
                int previousPercentChange = (previousRandom & (previousRandomPercent << 1)) - previousPercentOffset;
                float previousRandomFactor = (float)previousPercentChange / 100.0f;

                Struct_02058d40_6* nextKey = spawnScaleNode->pKey_0_;
                nextScaleX = nextKey->x_4_;
                nextScaleY = nextKey->y_8_;
                int nextRandom = rand();
                int nextRandomPercent = (int)nextKey->randomPercent_c_;
                int nextPercentOffset = (int)nextKey->randomPercent_c_;
                int nextPercentChange = (nextRandom & (nextRandomPercent << 1)) - nextPercentOffset;
                float nextRandomFactor = (float)nextPercentChange / 100.0f;

                int previousFrame = (int)previousSpawnScaleNode->pKey_0_->frame_0_;
                int nextFrame = (int)nextKey->frame_0_;
                int frameDifference = nextFrame - previousFrame;
                int elapsedFrames = (int)(emitterAge - (unsigned int)previousFrame);
                float randomFactorFrames = (float)elapsedFrames;
                float randomFactorStep = (nextRandomFactor - previousRandomFactor) / (float)frameDifference;
                float randomFactor = previousRandomFactor + randomFactorFrames * randomFactorStep;

                float scaleXFrames = (float)elapsedFrames;
                float scaleXStep = (nextScaleX - previousScaleX) / (float)frameDifference;
                particle->spawnScaleX_50_ = previousScaleX + scaleXFrames * scaleXStep;

                float scaleYFrames = (float)elapsedFrames;
                float scaleYStep = (nextScaleY - previousScaleY) / (float)frameDifference;
                particle->spawnScaleY_54_ = previousScaleY + scaleYFrames * scaleYStep;

                particle->spawnScaleX_50_ = particle->spawnScaleX_50_ + particle->spawnScaleX_50_ * randomFactor;
                particle->spawnScaleY_54_ = particle->spawnScaleY_54_ + particle->spawnScaleY_54_ * randomFactor;
            } else {
                Struct_02058d40_6* firstKey = spawnScaleNode->pKey_0_;
                float scaleX = firstKey->x_4_;
                float scaleY = firstKey->y_8_;
                int random = rand();
                int randomPercent = (int)firstKey->randomPercent_c_;
                int percentOffset = (int)firstKey->randomPercent_c_;
                int percentChange = (random & (randomPercent << 1)) - percentOffset;
                float randomFactor = (float)percentChange / 100.0f;
                particle->spawnScaleX_50_ = scaleX + scaleX * randomFactor;
                particle->spawnScaleY_54_ = scaleY + scaleY * randomFactor;
            }
        } else {
            Struct_02058d40_6* lastKey = previousSpawnScaleNode->pKey_0_;
            float scaleX = lastKey->x_4_;
            float scaleY = lastKey->y_8_;
            int random = rand();
            int randomPercent = (int)lastKey->randomPercent_c_;
            int percentOffset = (int)lastKey->randomPercent_c_;
            int percentChange = (random & (randomPercent << 1)) - percentOffset;
            float randomFactor = (float)percentChange / 100.0f;
            particle->spawnScaleX_50_ = scaleX + scaleX * randomFactor;
            particle->spawnScaleY_54_ = scaleY + scaleY * randomFactor;
        }
    }

    struct Struct_02058d40_7* scaleNode = (struct Struct_02058d40_7*)particle->pBeffResource_28_->scaleKeyLists_c8_[1].ElementAfter(NULL);
    if (scaleNode != NULL) {
        Struct_02058d40_6* scaleKey = scaleNode->pKey_0_;
        int random = rand();
        float randomFactor = ((float)((int)(scaleKey->randomPercent_c_ * 2.0f) & random) - scaleKey->randomPercent_c_) / 100.0f;
        particle->scaleX_13c_ = scaleKey->x_4_ + scaleKey->x_4_ * randomFactor;
        particle->scaleY_140_ = scaleNode->pKey_0_->y_8_ + scaleNode->pKey_0_->y_8_ * randomFactor;

        if (scaleKeys->keyCounts_8_[1] > 1) {
            particle->scaleKeyIndex_68_ = 1;
            struct Struct_02058d40_7* nextScaleNode = (struct Struct_02058d40_7*)particle->pBeffResource_28_->scaleKeyLists_c8_[1].GetNthElement(1);
            if (nextScaleNode != NULL) {
                Struct_02058d40_6* nextScaleKey = nextScaleNode->pKey_0_;
                int nextRandom = rand();
                int nextRandomPercent = (int)nextScaleKey->randomPercent_c_;
                int nextPercentOffset = (int)nextScaleKey->randomPercent_c_;
                int nextPercentChange = (nextRandom & (nextRandomPercent << 1)) - nextPercentOffset;
                float nextRandomFactor = (float)nextPercentChange / 100.0f;
                particle->targetScaleX_58_ = nextScaleKey->x_4_ + nextScaleKey->x_4_ * nextRandomFactor;
                particle->targetScaleY_5c_ = nextScaleNode->pKey_0_->y_8_ + nextScaleNode->pKey_0_->y_8_ * nextRandomFactor;

                particle->scaleXStep_44_ = (particle->targetScaleX_58_ - particle->scaleX_13c_) / (float)((int)nextScaleNode->pKey_0_->frame_0_ - (int)scaleNode->pKey_0_->frame_0_);
                particle->scaleYStep_48_ = (particle->targetScaleY_5c_ - particle->scaleY_140_) / (float)((int)nextScaleNode->pKey_0_->frame_0_ - (int)scaleNode->pKey_0_->frame_0_);
            }
        }
    }

    struct Struct_02058d40_3* angleKeys = (struct Struct_02058d40_3*)GetBeffParticleAngleKeys_02055150(particle->pBeffResource_28_);
    struct SignedAllocatorHeader* angleNode = particle->pBeffResource_28_->angleKeyList_e0_.ElementAfter(NULL);
    {
        int percentChange = (rand() & (angleKeys->randomPercent_2_ << 1)) - angleKeys->randomPercent_2_;
        float randomFactor = (float)percentChange / 100.0f;
        short baseAngle = angleKeys->baseAngle_0_;
        particle->angle_144_ = (float)baseAngle + (float)baseAngle * randomFactor;
    }
    if (particle->angle_144_ < 0.0f) particle->angle_144_ += 360.0f;
    if (particle->angle_144_ > 360.0f) particle->angle_144_ = particle->angle_144_ - 360.0f;

    if (angleKeys->keyCount_8_ > 1) {
        particle->angleKeyIndex_6a_ = 1;
        struct SignedAllocatorHeader* nextAngleNode = particle->pBeffResource_28_->angleKeyList_e0_.GetNthElement(1);
        if (nextAngleNode != NULL) {
            struct Struct_02058d40_9* nextAngleKeyNode = (struct Struct_02058d40_9*)nextAngleNode;
            Struct_02058d40_8* nextAngleKey = nextAngleKeyNode->pKey_0_;
            int random = rand();
            int randomPercent = (int)nextAngleKey->randomPercent_8_;
            int percentOffset = (int)nextAngleKey->randomPercent_8_;
            int nextPercentChange = (random & (randomPercent << 1)) - percentOffset;
            float nextRandomFactor = (float)nextPercentChange / 100.0f;
            particle->keyAngle_60_ = nextAngleKey->angle_4_ + nextAngleKey->angle_4_ * nextRandomFactor;

            struct Struct_02058d40_9* angleKeyNode = (struct Struct_02058d40_9*)angleNode;
            int frameDifference = nextAngleKeyNode->pKey_0_->frame_0_ - angleKeyNode->pKey_0_->frame_0_;
            particle->angleStep_4c_ = particle->keyAngle_60_ / (float)frameDifference;

            if (particle->angleStep_4c_ < 0.0f) particle->angleStep_4c_ += 360.0f;
            if (particle->angleStep_4c_ > 360.0f) particle->angleStep_4c_ = particle->angleStep_4c_ - 360.0f;
        }
    }

    struct Struct_02058d40_11* animationSettings = (struct Struct_02058d40_11*)GetBeffParticleSettings_02055108(particle->pBeffResource_28_);
    if (animationSettings->isAnimationLooped_4_ != 0) {
        particle->object_7c_.MaybeSetBCFGAnimation(0, 0);
    } else {
        particle->object_7c_.MaybeSetBCFGAnimation(0, 1);
    }

    if (animationSettings->isAngleStepNegatedRandomly_6_ != 0) {
        if (rand() % 2 != 0) {
            particle->angleStep_4c_ = 0.0f - particle->angleStep_4c_;
        }
    }

    struct Struct_02058d40_2* speedSettings = (struct Struct_02058d40_2*)GetBeffLaunchKeys_020550d8(particle->pBeffResource_28_);
    unsigned char speedRandomPercent = speedSettings->speedRandomPercent_17_;
    int speedReduction = rand() % speedRandomPercent;
    float speedFactor = (float)(100 - speedReduction) * 0.01f;
    particle->speed_78_ = particle->speed_78_ * speedFactor;
}
