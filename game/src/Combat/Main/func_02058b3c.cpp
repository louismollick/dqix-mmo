#include <globaldefs.h>
#include <NitroSDK/Memory/SignedAllocator.h>
#include <std_library_functions.h>
struct Struct_020546c8;
struct Struct_02058b3c { char unknown_0_[0xe0]; SignedAllocatorList angleKeyList_e0_; };
struct Struct_02058b3c_2 { unsigned int frame_0_; float angle_4_, randomPercent_8_; };
struct Struct_02058b3c_3 { Struct_02058b3c_2* pKey_0_; };
struct Struct_02058b3c_4 { char unknown_0_[8]; unsigned char keyCount_8_; };
struct Struct_02058b3c_5 { char unknown_0_[4]; unsigned int age_4_; char unknown_8_[0x20]; Struct_02058b3c* pBeffResource_28_; char unknown_2c_[0x20]; float angleStep_4c_; char unknown_50_[0x10]; float keyAngle_60_; char unknown_64_[6]; unsigned short angleKeyIndex_6a_; };
extern "C" void* GetBeffParticleAngleKeys_02055150(Struct_020546c8*);
// USA: AdvanceBeffParticleAngleKeys_02058b3c
extern "C" ARM void AdvanceBeffParticleAngleKeys_02058b3c(Struct_02058b3c_5* particle) {
    Struct_02058b3c_4* angleKeys = (Struct_02058b3c_4*)GetBeffParticleAngleKeys_02055150((Struct_020546c8*)particle->pBeffResource_28_);
    if (angleKeys->keyCount_8_ <= 1 || angleKeys->keyCount_8_ <= particle->angleKeyIndex_6a_) return;
    Struct_02058b3c_3* node = (Struct_02058b3c_3*)particle->pBeffResource_28_->angleKeyList_e0_.GetNthElement(particle->angleKeyIndex_6a_);
    if (!node || node->pKey_0_->frame_0_ >= particle->age_4_) return;
    particle->angleKeyIndex_6a_++;
    if (particle->angleKeyIndex_6a_ >= angleKeys->keyCount_8_) { particle->angleStep_4c_ = 0; return; }
    Struct_02058b3c_3* nextNode = (Struct_02058b3c_3*)particle->pBeffResource_28_->angleKeyList_e0_.GetNthElement(particle->angleKeyIndex_6a_);
    if (!nextNode) return;
    Struct_02058b3c_2* nextKey = nextNode->pKey_0_;
    int random = rand();
    int randomPercent = (int)nextKey->randomPercent_8_;
    float randomFactor = (float)((random & (randomPercent << 1)) - (int)nextKey->randomPercent_8_) / 100.0f;
    particle->keyAngle_60_ = nextKey->angle_4_ + nextKey->angle_4_ * randomFactor;
    particle->angleStep_4c_ = particle->keyAngle_60_ / (float)(int)(nextNode->pKey_0_->frame_0_ - node->pKey_0_->frame_0_);
    if (particle->angleStep_4c_ < 0.0f) particle->angleStep_4c_ += 360.0f;
    if (particle->angleStep_4c_ > 360.0f) particle->angleStep_4c_ -= 360.0f;
}
