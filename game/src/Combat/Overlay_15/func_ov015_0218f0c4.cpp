#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern AllocatorUnion gMainHeap_02114e20;
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

struct Struct_ov015_0218eef0;
extern "C" void InitViewerModel_ov015_0218eef0(struct Struct_ov015_0218eef0* viewerModel);

struct Struct_ov015_0218f0c4 {
    unsigned int unknown_0_;
    void* pTextureArenaSlot_4_;
    SafeAllocator* pModelAllocators_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    void* pAnimationBuffer_14_;
    unsigned int unknown_18_;
    unsigned char modelType_1c_;
    unsigned char unknown_1d_[3];
    void* pItemIds_20_;
    void* pModelObjects_24_;
    void* pEffectInstance_28_;
};

// USA: FreeViewerModelBuffers_ov015_0218f0c4
extern "C" ARM void FreeViewerModelBuffers_ov015_0218f0c4(void* model) {
    Struct_ov015_0218f0c4* viewerModel = (Struct_ov015_0218f0c4*)model;

    if (viewerModel->pModelAllocators_8_ != 0) {
        if (viewerModel->modelType_1c_ == 0 || viewerModel->modelType_1c_ == 1) {
            SafeAllocator* modelAllocator = viewerModel->pModelAllocators_8_;
            for (int i = 0; i < 10; i++, modelAllocator = (SafeAllocator*)((char*)modelAllocator + 0x14)) {
                void* partBuffer = modelAllocator->GetSignedAllocator();
                modelAllocator->Destroy();
                func_02012da4(&gMainHeap_02114e20, partBuffer);
            }
        } else {
            void* modelBuffer = viewerModel->pModelAllocators_8_->GetSignedAllocator();
            viewerModel->pModelAllocators_8_->Destroy();
            func_02012da4(&gMainHeap_02114e20, modelBuffer);
        }
        func_02012da4(&gMainHeap_02114e20, viewerModel->pModelAllocators_8_);
    }

    if (viewerModel->pItemIds_20_ != 0) func_02012da4(&gMainHeap_02114e20, viewerModel->pItemIds_20_);
    if (viewerModel->pAnimationBuffer_14_ != 0) func_02012da4(&gMainHeap_02114e20, viewerModel->pAnimationBuffer_14_);
    if (viewerModel->pModelObjects_24_ != 0) func_02012da4(&gMainHeap_02114e20, viewerModel->pModelObjects_24_);
    if (viewerModel->pEffectInstance_28_ != 0) func_02012da4(&gMainHeap_02114e20, viewerModel->pEffectInstance_28_);

    if (viewerModel->pTextureArenaSlot_4_ != 0) {
        *((unsigned char*)viewerModel->pTextureArenaSlot_4_ + 4) = 0;
    }

    InitViewerModel_ov015_0218eef0((struct Struct_ov015_0218eef0*)viewerModel);
}
