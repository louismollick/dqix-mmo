#include <globaldefs.h>
#include <NitroSDK/Memory/SignedAllocator.h>
#include <std_library_functions.h>

struct Struct_020546c8;
struct Struct_020589b8 { char unknown_0_[0xd4]; SignedAllocatorList ageScaleKeyList_d4_; };
struct Struct_020589b8_2 { unsigned int frame_0_; float x_4_; float y_8_; float randomPercent_c_; };
struct Struct_020589b8_3 { Struct_020589b8_2* pKey_0_; };
struct Struct_020589b8_4 { char unknown_0_[9]; unsigned char ageScaleKeyCount_9_; };
struct Struct_020589b8_5 {
    char unknown_0_[4];
    unsigned int age_4_;
    char unknown_8_[0x20];
    Struct_020589b8* pBeffResource_28_;
    char unknown_2c_[0x18];
    float scaleXStep_44_;
    float scaleYStep_48_;
    char unknown_4c_[0xc];
    float targetScaleX_58_;
    float targetScaleY_5c_;
    char unknown_60_[8];
    unsigned short scaleKeyIndex_68_;
};
extern "C" void* GetBeffParticleScaleKeys_02055138(Struct_020546c8*);

// USA: AdvanceBeffParticleScaleKeys_020589b8
extern "C" ARM void AdvanceBeffParticleScaleKeys_020589b8(Struct_020589b8_5* particle) {
    Struct_020589b8_4* scaleKeys = (Struct_020589b8_4*)GetBeffParticleScaleKeys_02055138((Struct_020546c8*)particle->pBeffResource_28_);
    if (scaleKeys->ageScaleKeyCount_9_ <= 1 || scaleKeys->ageScaleKeyCount_9_ <= particle->scaleKeyIndex_68_) return;
    Struct_020589b8_3* node = (Struct_020589b8_3*)particle->pBeffResource_28_->ageScaleKeyList_d4_.GetNthElement(particle->scaleKeyIndex_68_);
    if (!node || node->pKey_0_->frame_0_ >= particle->age_4_) return;
    particle->scaleKeyIndex_68_++;
    if (particle->scaleKeyIndex_68_ >= scaleKeys->ageScaleKeyCount_9_) {
        particle->scaleXStep_44_ = 0;
        particle->scaleYStep_48_ = 0;
        return;
    }
    Struct_020589b8_3* nextNode = (Struct_020589b8_3*)particle->pBeffResource_28_->ageScaleKeyList_d4_.GetNthElement(particle->scaleKeyIndex_68_);
    if (!nextNode) return;
    Struct_020589b8_2* nextKey = nextNode->pKey_0_;
    int random = rand();
    int randomPercent = (int)nextKey->randomPercent_c_;
    float randomFactor = (float)((random & (randomPercent << 1)) - (int)nextKey->randomPercent_c_) / 100.0f;
    float previousScaleX = particle->targetScaleX_58_;
    float previousScaleY = particle->targetScaleY_5c_;
    particle->targetScaleX_58_ = nextKey->x_4_ + nextKey->x_4_ * randomFactor;
    particle->targetScaleY_5c_ = nextNode->pKey_0_->y_8_ + nextNode->pKey_0_->y_8_ * randomFactor;
    particle->scaleXStep_44_ = (particle->targetScaleX_58_ - previousScaleX) / (float)(int)(nextNode->pKey_0_->frame_0_ - node->pKey_0_->frame_0_);
    particle->scaleYStep_48_ = (particle->targetScaleY_5c_ - previousScaleY) / (float)(int)(nextNode->pKey_0_->frame_0_ - node->pKey_0_->frame_0_);
}
