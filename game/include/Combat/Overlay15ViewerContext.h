#pragma once

class SafeAllocator;
class Object3D;
struct Struct_ov015_0218bcb0_2;
struct Struct_0205563c;

struct Struct_ov015_0218bcb0
{
    char* pScene_0_;
    Struct_ov015_0218bcb0_2* pTextureArenaSlot_4_;
    SafeAllocator* pModelAllocators_8_;
    const char* unknown_c_;
    void* unknown_10_;
    void* pAnimationBuffer_14_;
    unsigned int animationBufferSize_18_;
    unsigned char modelType_1c_;
    char unknown_1d_[3];
    int* pItemIds_20_;
    Object3D* pModelObjects_24_;
    Struct_0205563c* pEffectInstance_28_;
    char unknown_2c_[0xc];
    short unknown_38_;
    unsigned char unknown_3a_;
    unsigned char gender_3b_;
    char unknown_3c_[0xc];
    int isBattleMotionSet_48_;
    char unknown_4c_[0x10];
};

extern "C" int AllocateViewerModelBuffers_ov015_0218bcb0(void*);
extern "C" void FreeViewerModelBuffers_ov015_0218f0c4(void*);
extern "C" void func_ov015_0218c274(Struct_ov015_0218bcb0*, char*, int);
extern "C" void LoadViewerDollAnimations_ov015_0218c920(void*, int);
