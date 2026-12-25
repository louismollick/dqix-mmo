#include <globaldefs.h>

struct Struct_020546c8;

extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffSpawnPlacement_02055090(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffEmitterTransformKeys_020550a8(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffSpawnConfig_020550c0(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffLaunchKeys_020550d8(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleColorKeys_02055120(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleScaleKeys_02055138(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffParticleAngleKeys_02055150(struct Struct_020546c8* beffResource);
extern "C" void* GetBeffSizeKeys_02055168(struct Struct_020546c8* beffResource);
extern "C" void func_020546c8(struct Struct_020546c8* arg0);

struct Struct_020546c8 {
    void* unknown_0_;
    void* pBeffFile_4_;
};

struct Struct_02055180 {
    void* pSections_0_[9];
};

struct Struct_02055180_2 {
    void* pKeys_0_[2];
};

struct Struct_02055180_3 {
    void* pSpawnRateKeys_0_[1];
};

struct Struct_02055180_4 {
    void* pKeys_0_[4];
};

struct Struct_02055180_5 {
    void* pSizeScaleKeys_0_[3];
    void* pAngleKeys_c_[3];
    void* pOffsetKeys_18_[3];
};

#define RELOCATE(slot) (slot) = (char*)beffResource->pBeffFile_4_ + (int)(slot)

// USA: LoadBeffResource_02055180
extern "C" ARM int LoadBeffResource_02055180(struct Struct_020546c8* beffResource, void* allocator, void* beffFile, void* beffFileSize) {
    if (allocator == 0) {
        return 0;
    }
    if (beffFile == 0) {
        return 0;
    }
    if (beffFileSize == 0) {
        return 0;
    }

    beffResource->unknown_0_    = allocator;
    beffResource->pBeffFile_4_ = beffFile;

    struct Struct_02055180* sectionTable = (struct Struct_02055180*)GetBeffFile_02055080(beffResource);
    if (sectionTable == 0) {
        return 0;
    }
    for (int i = 0; i < 9; i++) {
        RELOCATE(sectionTable->pSections_0_[i]);
    }

    struct Struct_02055180_2* spawnPlacement = (struct Struct_02055180_2*)GetBeffSpawnPlacement_02055090(beffResource);
    if (spawnPlacement == 0) {
        return 0;
    }
    RELOCATE(spawnPlacement->pKeys_0_[0]);
    RELOCATE(spawnPlacement->pKeys_0_[1]);

    struct Struct_02055180_5* emitterTransformKeys = (struct Struct_02055180_5*)GetBeffEmitterTransformKeys_020550a8(beffResource);
    if (emitterTransformKeys == 0) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        RELOCATE(emitterTransformKeys->pSizeScaleKeys_0_[i]);
        RELOCATE(emitterTransformKeys->pAngleKeys_c_[i]);
        RELOCATE(emitterTransformKeys->pOffsetKeys_18_[i]);
    }

    struct Struct_02055180_3* spawnConfig = (struct Struct_02055180_3*)GetBeffSpawnConfig_020550c0(beffResource);
    if (spawnConfig == 0) {
        return 0;
    }
    RELOCATE(spawnConfig->pSpawnRateKeys_0_[0]);

    struct Struct_02055180_4* launchKeys = (struct Struct_02055180_4*)GetBeffLaunchKeys_020550d8(beffResource);
    if (launchKeys == 0) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        RELOCATE(launchKeys->pKeys_0_[i]);
    }

    struct Struct_02055180_2* colorKeys = (struct Struct_02055180_2*)GetBeffParticleColorKeys_02055120(beffResource);
    if (colorKeys == 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        RELOCATE(colorKeys->pKeys_0_[i]);
    }

    struct Struct_02055180_2* scaleKeys = (struct Struct_02055180_2*)GetBeffParticleScaleKeys_02055138(beffResource);
    if (scaleKeys == 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        RELOCATE(scaleKeys->pKeys_0_[i]);
    }

    struct Struct_02055180_2* angleKeys = (struct Struct_02055180_2*)GetBeffParticleAngleKeys_02055150(beffResource);
    if (angleKeys == 0) {
        return 0;
    }
    RELOCATE(angleKeys->pKeys_0_[1]);

    struct Struct_02055180_4* sizeKeys = (struct Struct_02055180_4*)GetBeffSizeKeys_02055168(beffResource);
    if (sizeKeys == 0) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        RELOCATE(sizeKeys->pKeys_0_[i]);
    }

    func_020546c8(beffResource);
    return 1;
}
