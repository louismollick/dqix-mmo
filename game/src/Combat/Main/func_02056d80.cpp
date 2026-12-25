#include <globaldefs.h>
#include <NitroSDK/Memory/SignedAllocator.h>

struct Struct_02056d80_6 {
    int frame_0_;
    union {
        float value_4_;
        unsigned int unsignedValue_4_;
    };
    float directionY_8_;
    float directionZ_c_;
};
struct Struct_020557a4 {
    Struct_02056d80_6* pKey_0_;
};
struct Struct_020546c8 {
    unsigned char unknown_0_[8];
    SignedAllocatorList sizeScaleKeyLists_8_[3];
    SignedAllocatorList directionAngleKeyLists_2c_[3];
    SignedAllocatorList offsetKeyLists_50_[3];
    SignedAllocatorList spawnRateKeyList_74_;
    SignedAllocatorList launchValueKeyLists_80_[3];
    SignedAllocatorList baseDirectionKeyList_a4_;
    SignedAllocatorList colorKeyLists_b0_[4];
    unsigned char angleKeyList_e0_[12];
    SignedAllocatorList sizeKeyLists_ec_[4];
    SignedAllocatorList keyframes_11c_;
};
struct Struct_02056d80_5 {
    unsigned char unknown_0_[16];
    unsigned char sizeKeyCounts_10_[4];
};
struct Struct_02056d80_7 {
    unsigned char unknown_0_[0x24];
    unsigned char sizeScaleKeyCounts_24_[3];
    unsigned char angleKeyCounts_27_[3];
    unsigned char offsetKeyCounts_2a_[3];
};
struct Struct_02056d80_8 {
    unsigned char unknown_0_[4];
    unsigned char spawnRateKeyCount_4_;
};
struct Struct_02056d80 {
    unsigned char unknown_0_[16];
    unsigned char launchValueKeyCounts_10_[3];
    unsigned char baseDirectionKeyCount_13_;
};
struct Struct_02056d80_2 {
    unsigned char spawnDuration_0_;
    unsigned char startDelay_1_;
    unsigned char isLooped_2_;
    unsigned char isEndingParticlesWithEmitter_3_;
};
struct Struct_02056d80_3 {
    unsigned char unknown_0_[12];
    unsigned short keyframeCount_c_;
};
struct Struct_02056d80_4 {
    int unknown_0_;
    int age_4_;
    int lifetime_8_;
    unsigned char isLooped_c_;
    unsigned char unknown_d_[0x1b];
    void* pAllocator_28_;
    int unknown_2c_;
    Struct_020546c8* pBeffResource_30_;
    unsigned char unknown_34_[4];
    unsigned char isEndingParticlesWithEmitter_38_;
    unsigned char unknown_39_[0x13];
    float sizeSteps_4c_[4];
    unsigned short sizeKeyIndices_5c_[4];
    float sizeScaleSteps_64_[3];
    float angleSteps_70_[3];
    float offsetSteps_7c_[3];
    unsigned short sizeScaleKeyIndices_88_[3];
    unsigned short angleKeyIndices_8e_[3];
    unsigned short offsetKeyIndices_94_[3];
    unsigned char unknown_9a_[2];
    float spawnRateStep_9c_;
    unsigned short spawnRateKeyIndex_a0_;
    unsigned char unknown_a2_[2];
    float launchValueSteps_a4_[3];
    float baseDirectionSteps_b0_[3];
    unsigned short launchValueKeyIndices_bc_[3];
    unsigned short baseDirectionKeyIndex_c2_;
    unsigned char unknown_c4_[0x54];
    float sizes_118_[4];
    float sizeScale_128_[3];
    float angles_134_[3];
    float offset_140_[3];
    float spawnRate_14c_;
    int spawnTimer_150_;
    int startDelay_154_;
    float launchValues_158_[3];
    float baseDirection_164_[3];
};

extern "C" int GetBeffSizeKeys_02055168(Struct_020546c8*);
extern "C" void* GetBeffEmitterTransformKeys_020550a8(Struct_020546c8*);
extern "C" void* GetBeffSpawnConfig_020550c0(Struct_020546c8*);
extern "C" void* GetBeffLaunchKeys_020550d8(Struct_020546c8*);
extern "C" void* func_020550f0(Struct_020546c8*);
extern "C" void* GetBeffSpawnPlacement_02055090(Struct_020546c8*);
extern "C" float GetBeffKeyValueStep_020578e8(Struct_020557a4*, Struct_020557a4*);

// USA: StartBeffEmitter_02056d80
extern "C" ARM void StartBeffEmitter_02056d80(Struct_02056d80_4* emitter) {
    if (!emitter->pBeffResource_30_ || !emitter->pAllocator_28_) return;
    Struct_02056d80_5* sizeKeys = (Struct_02056d80_5*)GetBeffSizeKeys_02055168(emitter->pBeffResource_30_);
    Struct_020557a4* firstKey;
    Struct_020557a4* secondKey;
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeKeyLists_ec_[0].ElementAfter(0);
    emitter->sizes_118_[0] = firstKey->pKey_0_->value_4_;
    if (sizeKeys->sizeKeyCounts_10_[0] > 1) {
        emitter->sizeKeyIndices_5c_[0] = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->colorKeyLists_b0_[0].GetNthElement(1);
        if (secondKey) emitter->sizeSteps_4c_[0] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
    }
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeKeyLists_ec_[1].ElementAfter(0);
    emitter->sizes_118_[1] = firstKey->pKey_0_->value_4_;
    if (sizeKeys->sizeKeyCounts_10_[1] > 1) {
        emitter->sizeKeyIndices_5c_[1] = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->colorKeyLists_b0_[1].GetNthElement(1);
        if (secondKey) emitter->sizeSteps_4c_[1] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
    }
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeKeyLists_ec_[2].ElementAfter(0);
    emitter->sizes_118_[2] = firstKey->pKey_0_->value_4_;
    if (sizeKeys->sizeKeyCounts_10_[2] > 1) {
        emitter->sizeKeyIndices_5c_[2] = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->colorKeyLists_b0_[2].GetNthElement(1);
        if (secondKey) emitter->sizeSteps_4c_[2] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
    }
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeKeyLists_ec_[3].ElementAfter(0);
    emitter->sizes_118_[3] = firstKey->pKey_0_->value_4_;
    if (sizeKeys->sizeKeyCounts_10_[3] > 1) {
        emitter->sizeKeyIndices_5c_[3] = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->colorKeyLists_b0_[3].GetNthElement(1);
        if (secondKey) emitter->sizeSteps_4c_[3] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
    }
    Struct_02056d80_7* emitterTransformKeys = (Struct_02056d80_7*)GetBeffEmitterTransformKeys_020550a8(emitter->pBeffResource_30_);
    for (int i = 0; i < 3; i++) {
        firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeScaleKeyLists_8_[i].ElementAfter(0);
        emitter->sizeScale_128_[i] = firstKey->pKey_0_->value_4_;
        if (emitterTransformKeys->sizeScaleKeyCounts_24_[i] > 1) {
            emitter->sizeScaleKeyIndices_88_[i] = 1;
            secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->sizeScaleKeyLists_8_[i].GetNthElement(emitter->sizeScaleKeyIndices_88_[i]);
            if (secondKey) emitter->sizeScaleSteps_64_[i] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
        }
    }
    for (int i = 0; i < 3; i++) {
        firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->directionAngleKeyLists_2c_[i].ElementAfter(0);
        emitter->angles_134_[i] = firstKey->pKey_0_->value_4_;
        if (emitterTransformKeys->angleKeyCounts_27_[i] > 1) {
            emitter->angleKeyIndices_8e_[i] = 1;
            secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->directionAngleKeyLists_2c_[i].GetNthElement(emitter->angleKeyIndices_8e_[i]);
            if (secondKey) emitter->angleSteps_70_[i] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
        }
    }
    for (int i = 0; i < 3; i++) {
        firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->offsetKeyLists_50_[i].ElementAfter(0);
        emitter->offset_140_[i] = firstKey->pKey_0_->value_4_;
        if (emitterTransformKeys->offsetKeyCounts_2a_[i] > 1) {
            emitter->offsetKeyIndices_94_[i] = 1;
            secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->offsetKeyLists_50_[i].GetNthElement(emitter->offsetKeyIndices_94_[i]);
            if (secondKey) emitter->offsetSteps_7c_[i] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
        }
    }
    Struct_02056d80_8* spawnConfig = (Struct_02056d80_8*)GetBeffSpawnConfig_020550c0(emitter->pBeffResource_30_);
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->spawnRateKeyList_74_.ElementAfter(0);
    emitter->spawnRate_14c_ = (float)firstKey->pKey_0_->unsignedValue_4_;
    if (spawnConfig->spawnRateKeyCount_4_ > 1) {
        emitter->spawnRateKeyIndex_a0_ = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->spawnRateKeyList_74_.GetNthElement(1);
        if (secondKey) emitter->spawnRateStep_9c_ = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
    }
    Struct_02056d80* launchKeys = (Struct_02056d80*)GetBeffLaunchKeys_020550d8(emitter->pBeffResource_30_);
    for (int i = 0; i < 3; i++) {
        firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->launchValueKeyLists_80_[i].ElementAfter(0);
        emitter->launchValues_158_[i] = firstKey->pKey_0_->value_4_;
        if (launchKeys->launchValueKeyCounts_10_[i] > 1) {
            emitter->launchValueKeyIndices_bc_[i] = 1;
            secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->launchValueKeyLists_80_[i].GetNthElement(emitter->launchValueKeyIndices_bc_[i]);
            if (secondKey) emitter->launchValueSteps_a4_[i] = GetBeffKeyValueStep_020578e8(firstKey, secondKey);
        }
    }
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->baseDirectionKeyList_a4_.ElementAfter(0);
    emitter->baseDirection_164_[0] = firstKey->pKey_0_->value_4_;
    emitter->baseDirection_164_[1] = firstKey->pKey_0_->directionY_8_;
    emitter->baseDirection_164_[2] = firstKey->pKey_0_->directionZ_c_;
    if (launchKeys->baseDirectionKeyCount_13_ > 1) {
        emitter->baseDirectionKeyIndex_c2_ = 1;
        secondKey = (Struct_020557a4*)emitter->pBeffResource_30_->baseDirectionKeyList_a4_.GetNthElement(1);
        if (secondKey) {
            emitter->baseDirectionSteps_b0_[0] = (secondKey->pKey_0_->value_4_ - firstKey->pKey_0_->value_4_) / (float)(secondKey->pKey_0_->frame_0_ - firstKey->pKey_0_->frame_0_);
            emitter->baseDirectionSteps_b0_[1] = (secondKey->pKey_0_->directionY_8_ - firstKey->pKey_0_->directionY_8_) / (float)(secondKey->pKey_0_->frame_0_ - firstKey->pKey_0_->frame_0_);
            emitter->baseDirectionSteps_b0_[2] = (secondKey->pKey_0_->directionZ_c_ - firstKey->pKey_0_->directionZ_c_) / (float)(secondKey->pKey_0_->frame_0_ - firstKey->pKey_0_->frame_0_);
        }
    }
    Struct_02056d80_2* emitterSettings = (Struct_02056d80_2*)func_020550f0(emitter->pBeffResource_30_);
    emitter->age_4_ = 0;
    emitter->lifetime_8_ = emitterSettings->spawnDuration_0_ + emitterSettings->startDelay_1_;
    emitter->isLooped_c_ = emitterSettings->isLooped_2_;
    emitter->isEndingParticlesWithEmitter_38_ = emitterSettings->isEndingParticlesWithEmitter_3_;
    emitter->startDelay_154_ = emitterSettings->startDelay_1_;
    if (emitterSettings->isLooped_2_) emitter->isLooped_c_ = 1;
    if (((Struct_02056d80_3*)GetBeffSpawnPlacement_02055090(emitter->pBeffResource_30_))->keyframeCount_c_ == 0) return;
    firstKey = (Struct_020557a4*)emitter->pBeffResource_30_->keyframes_11c_.ElementAfter(0);
    emitter->spawnTimer_150_ = firstKey->pKey_0_->frame_0_;
}
