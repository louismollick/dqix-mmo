#include <globaldefs.h>
#include <std_library_functions.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Combat/Overlay15ViewerContext.h"

struct Struct_ov015_0218bcb0_2
{
    void* pTextureArenas_0_;
    unsigned char isInUse_4_;
    char unknown_5_[3];
};

struct Struct_0205563c;

struct Struct_ov015_02193d80
{
    unsigned int allocatorSizes_0_[7];
};

struct Struct_ov015_02193df0
{
    unsigned int allocatorSizes_0_[11][2];
};

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" Struct_ov015_0218bcb0_2* func_ov015_021931f8(char* arg0);
extern "C" Struct_ov015_0218bcb0_2* func_ov015_0219322c(char* arg0);
extern "C" Struct_ov015_0218bcb0_2* func_ov015_02193260(char* arg0);
extern "C" void InitBeffEffect_0205563c(Struct_0205563c* beffEffect);

extern AllocatorUnion gMainHeap_02114e20;
extern const Struct_ov015_02193d80 data_ov015_02193d80;
extern const Struct_ov015_02193df0 gViewerAllocatorSizeTable_ov015_02193df0;

// USA: AllocateViewerModelBuffers_ov015_0218bcb0
extern "C" ARM int AllocateViewerModelBuffers_ov015_0218bcb0(void* model)
{
    Struct_ov015_0218bcb0* viewerModel = static_cast<Struct_ov015_0218bcb0*>(model);
    if (viewerModel->modelType_1c_ == 0 || viewerModel->modelType_1c_ == 1)
    {
        Struct_ov015_02193df0 partAllocatorSizes = gViewerAllocatorSizeTable_ov015_02193df0;
        viewerModel->pModelAllocators_8_ = (SafeAllocator*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 10 * sizeof(SafeAllocator));
        if (viewerModel->pModelAllocators_8_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        viewerModel->pModelObjects_24_ = (Object3D*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 10 * sizeof(Object3D));
        if (viewerModel->pModelObjects_24_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        for (int i = 0; i < 10; i++)
        {
            viewerModel->pModelAllocators_8_[i].ResetAllocatorPointer();
            void* partBuffer = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, partAllocatorSizes.allocatorSizes_0_[i][viewerModel->modelType_1c_]);
            if (partBuffer == NULL)
                return 0;
            viewerModel->pModelAllocators_8_[i].CreateTypeA(partBuffer, partAllocatorSizes.allocatorSizes_0_[i][viewerModel->modelType_1c_]);
            viewerModel->pModelAllocators_8_[i].Reset();
            viewerModel->pModelObjects_24_[i].Initialize();
        }
        viewerModel->pItemIds_20_ = (int*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 10 * sizeof(int));
        if (viewerModel->pItemIds_20_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        memset(viewerModel->pItemIds_20_, -1, 10 * sizeof(int));
        viewerModel->pItemIds_20_[0] = 0x32cf;
        viewerModel->pItemIds_20_[1] = 0x3f57;
        viewerModel->pItemIds_20_[2] = 0x233c;
        viewerModel->pItemIds_20_[3] = 0x2328;
        viewerModel->pItemIds_20_[4] = 0x2328;
        viewerModel->pItemIds_20_[5] = 0x36b7;
        viewerModel->pItemIds_20_[6] = 0x42e0;
        if (viewerModel->modelType_1c_ == 0)
            viewerModel->pTextureArenaSlot_4_ = func_ov015_021931f8(viewerModel->pScene_0_);
        else
            viewerModel->pTextureArenaSlot_4_ = func_ov015_0219322c(viewerModel->pScene_0_);
        if (viewerModel->pTextureArenaSlot_4_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        viewerModel->pTextureArenaSlot_4_->isInUse_4_ = 1;
        viewerModel->animationBufferSize_18_ = partAllocatorSizes.allocatorSizes_0_[10][viewerModel->modelType_1c_];
        viewerModel->pAnimationBuffer_14_ = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, viewerModel->animationBufferSize_18_);
        if (viewerModel->pAnimationBuffer_14_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
    }
    else
    {
        Struct_ov015_02193d80 modelAllocatorSizes = data_ov015_02193d80;
        viewerModel->pModelAllocators_8_ = (SafeAllocator*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(SafeAllocator));
        if (viewerModel->pModelAllocators_8_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        viewerModel->pModelAllocators_8_->ResetAllocatorPointer();
        void* modelBuffer = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, modelAllocatorSizes.allocatorSizes_0_[viewerModel->modelType_1c_]);
        if (modelBuffer == NULL)
            return 0;
        viewerModel->pModelAllocators_8_->CreateTypeA(modelBuffer, modelAllocatorSizes.allocatorSizes_0_[viewerModel->modelType_1c_]);
        viewerModel->pModelAllocators_8_->Reset();
        viewerModel->pTextureArenaSlot_4_ = func_ov015_02193260(viewerModel->pScene_0_);
        if (viewerModel->pTextureArenaSlot_4_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        viewerModel->pTextureArenaSlot_4_->isInUse_4_ = 1;
        if (viewerModel->modelType_1c_ == 2 || viewerModel->modelType_1c_ == 3)
        {
            viewerModel->animationBufferSize_18_ = 0xc000;
            viewerModel->pAnimationBuffer_14_ = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, viewerModel->animationBufferSize_18_);
            if (viewerModel->pAnimationBuffer_14_ == NULL)
            {
                FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
                return 0;
            }
        }
        viewerModel->pModelObjects_24_ = (Object3D*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, sizeof(Object3D));
        if (viewerModel->pModelObjects_24_ == NULL)
        {
            FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
            return 0;
        }
        viewerModel->pModelObjects_24_->Initialize();
        if (viewerModel->modelType_1c_ == 4)
        {
            viewerModel->pEffectInstance_28_ = (Struct_0205563c*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x1c);
            if (viewerModel->pEffectInstance_28_ == NULL)
            {
                FreeViewerModelBuffers_ov015_0218f0c4(viewerModel);
                return 0;
            }
            InitBeffEffect_0205563c(viewerModel->pEffectInstance_28_);
        }
    }
    return 1;
}
