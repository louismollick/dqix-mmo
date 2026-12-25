#include <globaldefs.h>
#include <NitroSDK/Memory/SignedAllocator.h>

struct Struct_020546c8;
struct Struct_02058750_5 { char unknown_0_[0xb0]; SignedAllocatorList colorKeyLists_b0_[2]; };
struct Struct_02058750 { unsigned int frame_0_; unsigned int value_4_; };
struct Struct_02058750_2 { Struct_02058750* pKey_0_; };
struct Struct_02058750_3 { char unknown_0_[8]; unsigned char keyCounts_8_[2]; };
struct Struct_02058750_4 {
    char unknown_0_[4];
    unsigned int age_4_;
    char unknown_8_[0x20];
    Struct_02058750_5* pBeffResource_28_;
    char unknown_2c_[4];
    float lifetimeScale_30_;
    float redStep_34_;
    float greenStep_38_;
    float blueStep_3c_;
    float alphaStep_40_;
    char unknown_44_[0x20];
    unsigned short keyIndices_64_[2];
};
extern "C" void* GetBeffParticleColorKeys_02055120(Struct_020546c8*);

// USA: AdvanceBeffParticleColorKeys_02058750
extern "C" ARM void AdvanceBeffParticleColorKeys_02058750(Struct_02058750_4* particle) {
    Struct_02058750_3* colorKeys = (Struct_02058750_3*)GetBeffParticleColorKeys_02055120((Struct_020546c8*)particle->pBeffResource_28_);
    if (colorKeys->keyCounts_8_[0] > 1 && colorKeys->keyCounts_8_[0] > particle->keyIndices_64_[0]) {
        Struct_02058750_2* node = (Struct_02058750_2*)particle->pBeffResource_28_->colorKeyLists_b0_[0].GetNthElement(particle->keyIndices_64_[0]);
        if (node && node->pKey_0_->frame_0_ < particle->age_4_) {
            particle->keyIndices_64_[0]++;
            if (particle->keyIndices_64_[0] >= colorKeys->keyCounts_8_[0]) {
                particle->redStep_34_ = 0;
                particle->greenStep_38_ = 0;
                particle->blueStep_3c_ = 0;
            } else {
                Struct_02058750_2* nextNode = (Struct_02058750_2*)particle->pBeffResource_28_->colorKeyLists_b0_[0].GetNthElement(particle->keyIndices_64_[0]);
                if (nextNode) {
                    unsigned int red;
                    unsigned int green;
                    unsigned int blue;
                    unsigned int nextRed;
                    unsigned int nextGreen;
                    unsigned int nextBlue;
                    Struct_02058750* key;
                    Struct_02058750* nextKey;
                    key = node->pKey_0_;
                    nextKey = nextNode->pKey_0_;
                    red = key->value_4_ & 0x1f;
                    green = (key->value_4_ & 0x3e0) >> 5;
                    blue = (key->value_4_ & 0x7c00) >> 10;
                    nextRed = nextKey->value_4_ & 0x1f;
                    nextGreen = (nextKey->value_4_ & 0x3e0) >> 5;
                    nextBlue = (nextKey->value_4_ & 0x7c00) >> 10;
                    particle->redStep_34_ = (float)(nextRed - red) / (float)(int)(nextKey->frame_0_ - key->frame_0_);
                    particle->greenStep_38_ = (float)(nextGreen - green) / (float)(int)(nextNode->pKey_0_->frame_0_ - node->pKey_0_->frame_0_);
                    particle->blueStep_3c_ = (float)(nextBlue - blue) / (float)(int)(nextNode->pKey_0_->frame_0_ - node->pKey_0_->frame_0_);
                }
            }
        }
    }
    if (colorKeys->keyCounts_8_[1] > 1 && colorKeys->keyCounts_8_[1] > particle->keyIndices_64_[1]) {
        Struct_02058750_2* alphaNode = (Struct_02058750_2*)particle->pBeffResource_28_->colorKeyLists_b0_[1].GetNthElement(particle->keyIndices_64_[1]);
        if (alphaNode && (float)alphaNode->pKey_0_->frame_0_ * particle->lifetimeScale_30_ < (float)particle->age_4_) {
            particle->keyIndices_64_[1]++;
            if (particle->keyIndices_64_[1] >= colorKeys->keyCounts_8_[1]) {
                particle->alphaStep_40_ = 0;
            } else {
                Struct_02058750_2* nextAlphaNode = (Struct_02058750_2*)particle->pBeffResource_28_->colorKeyLists_b0_[1].GetNthElement(particle->keyIndices_64_[1]);
                if (nextAlphaNode) {
                    Struct_02058750* alphaKey = alphaNode->pKey_0_;
                    float alphaKeyFrame = (float)alphaKey->frame_0_ * particle->lifetimeScale_30_;
                    Struct_02058750* nextAlphaKey = nextAlphaNode->pKey_0_;
                    float nextAlphaKeyFrame = (float)nextAlphaKey->frame_0_ * particle->lifetimeScale_30_;
                    float alphaDifference = (float)(int)(nextAlphaKey->value_4_ - alphaKey->value_4_);
                    particle->alphaStep_40_ = alphaDifference / (nextAlphaKeyFrame - alphaKeyFrame);
                }
            }
        }
    }
}
