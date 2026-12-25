#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

struct BeffResource_02054f80 {
    int allocator_0_;
    int beffFile_4_;
    SignedAllocatorList sizeScaleKeyLists_8_[3];
    SignedAllocatorList directionAngleKeyLists_2c_[3];
    SignedAllocatorList offsetKeyLists_50_[3];
    SignedAllocatorList spawnRateKeyList_74_;
    SignedAllocatorList unknown_80_[3];
    SignedAllocatorList baseDirectionKeyList_a4_;
    SignedAllocatorList colorKeyList_b0_;
    SignedAllocatorList alphaKeyList_bc_;
    SignedAllocatorList spawnScaleKeyList_c8_;
    SignedAllocatorList ageScaleKeyList_d4_;
    SignedAllocatorList angleKeyList_e0_;
    SignedAllocatorList sizeXKeyList_ec_;
    SignedAllocatorList sizeYKeyList_f8_;
    SignedAllocatorList sizeZKeyList_104_;
    SignedAllocatorList unknown_110_;
    SignedAllocatorList keyframes_11c_;
};

// USA: InitBeffResource_02054f80
extern "C" ARM void InitBeffResource_02054f80(BeffResource_02054f80* beffResource) {
    beffResource->allocator_0_ = 0;
    beffResource->beffFile_4_ = 0;

    for (int i = 0; i < 3; i++) {
        beffResource->sizeScaleKeyLists_8_[i].Initialize(4);
        beffResource->directionAngleKeyLists_2c_[i].Initialize(4);
        beffResource->offsetKeyLists_50_[i].Initialize(4);
        beffResource->unknown_80_[i].Initialize(4);
    }

    beffResource->spawnRateKeyList_74_.Initialize(4);
    beffResource->baseDirectionKeyList_a4_.Initialize(4);
    beffResource->colorKeyList_b0_.Initialize(4);
    beffResource->alphaKeyList_bc_.Initialize(4);
    beffResource->spawnScaleKeyList_c8_.Initialize(4);
    beffResource->ageScaleKeyList_d4_.Initialize(4);
    beffResource->angleKeyList_e0_.Initialize(4);
    beffResource->sizeXKeyList_ec_.Initialize(4);
    beffResource->sizeYKeyList_f8_.Initialize(4);
    beffResource->sizeZKeyList_104_.Initialize(4);
    beffResource->unknown_110_.Initialize(4);
    beffResource->keyframes_11c_.Initialize(4);
}
