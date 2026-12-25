#if defined(jpn)
#define R(j,u) (j)
#define data_ov008_0218b490 data_ov008_0218c0f1
#define data_ov014_021896d4 data_ov014_0218a4e4
#define data_ov014_0218981c data_ov014_0218a5fc
#define data_ov015_02193d20 data_ov015_02194850
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#define data_ov015_0219415c data_ov015_02194c9c
#define data_ov015_02194160 data_ov015_02194ca0
#define data_ov015_02194167 data_ov015_02194ca7
#define func_ov008_0218aee4 func_ov008_0218bb50
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Graphics3D/Animation.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

extern "C" void __clear(void*, unsigned long);
struct TextureVRAMArea_0203d028;
struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(ObjectArchiveLoadInfo_0203d028_11*);
struct Struct_0204a120_2;
struct KeyControlledCamera_020a3568;
extern "C" Struct_0204a120_2* func_020100cc(char*);
extern "C" void InitKeyControlledCamera_020a2cf0(Struct_0204a120_2*);
extern "C" void SetKeyControlledCameraMode_020a3568(KeyControlledCamera_020a3568*, int);
Nitro3DRenderContext* GetModel3DContext(Model3D*);
extern "C" void func_ov015_0218bb3c(Nitro3DRenderCommandHandler*);
extern char data_ov015_02194078[];
extern char data_ov015_02194052[];
extern char data_ov015_0219415c[];
extern char data_ov015_02194160[];
extern char data_ov015_02194167[];
extern Vector3i data_ov015_02193d20;
#if defined(jpn)
struct Struct_ov015_02193fe0 { unsigned char targetBoneIndex_2_; unsigned char eyeBoneIndex_1_; unsigned char positionBoneIndex_0_; };
#else
struct Struct_ov015_02193fe0 { unsigned char positionBoneIndex_0_; unsigned char eyeBoneIndex_1_; unsigned char targetBoneIndex_2_; };
#endif
extern Struct_ov015_02193fe0 data_ov015_02193fe0;
struct Struct_ov015_0218e2a4 { TextureVRAMArea_0203d028* pTextureArenas_0_; };
struct Struct_ov015_0218e2a4_2 {
    int unknown_0_;
    Struct_ov015_0218e2a4* pTextureArenaSlot_4_;
    SafeAllocator* pModelAllocators_8_;
    int pName_c_;
    char unknown_10_[0xc];
    unsigned char modelType_1c_;
    char unknown_1d_[7];
    Object3D* pModelObjects_24_;
    char unknown_28_[0x1c];
    int animationFlags_44_;
};
struct Struct_ov015_0218e2a4_3 { int pLabel_0_; int pFileName_4_; };

// USA: LoadViewerCameraModel_ov015_0218e2a4
extern "C" ARM int LoadViewerCameraModel_ov015_0218e2a4(Struct_ov015_0218e2a4_2* model, Struct_ov015_0218e2a4_3* menuEntry) {
    if (!menuEntry->pFileName_4_) return 0;
    char chrPath[0x20];
    __clear(chrPath, 0x20);
    model->pModelAllocators_8_->Reset();
    int isLoaded = 1;
    TextureVRAMArea_0203d028* textureArena = model->pTextureArenaSlot_4_->pTextureArenas_0_;
    ((TextureArena*)(textureArena))->Reset();
    ((TextureArena*)((char*)textureArena))->Restore();
    if (model->modelType_1c_ == 5) sprintf(chrPath, data_ov015_02194078, menuEntry->pFileName_4_);
    else sprintf(chrPath, data_ov015_02194052, menuEntry->pFileName_4_);
    BackgroundLoader::AddLockGlobal();
    unsigned int chrFileSize = 0;
    if (!LoadFileIntoMemory(chrPath, g_fileScratchSpace, &chrFileSize)) isLoaded = 0;
    else {
        ObjectArchiveLoadInfo loadInfo;
        ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        SafeAllocator* modelAllocator = model->pModelAllocators_8_;
        const void* chrFileData = g_fileScratchSpace;
        unsigned int fileSize = chrFileSize;
        int isCopiedToAllocator = 1;
        loadInfo.allocator = modelAllocator;
        loadInfo.fileData = chrFileData;
        loadInfo.unk_8 = fileSize;
        loadInfo.unk_10 = isCopiedToAllocator;
        model->pModelObjects_24_->LoadFromCHRArchive(&loadInfo);
        Model3D* cameraModel = model->pModelObjects_24_->pModel_;
        data_ov015_02193fe0.eyeBoneIndex_1_ = cameraModel->GetBoneIndex(data_ov015_0219415c);
        data_ov015_02193fe0.targetBoneIndex_2_ = cameraModel->GetBoneIndex(data_ov015_02194160);
        data_ov015_02193fe0.positionBoneIndex_0_ = cameraModel->GetBoneIndex(data_ov015_02194167);
        Nitro3DRenderContext* renderContext = GetModel3DContext(cameraModel);
        Nitro3D_SetRenderHook(renderContext, func_ov015_0218bb3c, 0, 6, 3);
        renderContext->flags |= 4;
        Vector3i scale = data_ov015_02193d20;
        model->pModelObjects_24_->SetScale(&scale);
        model->pModelObjects_24_->MaybeSetBCFGAnimation(0, model->animationFlags_44_);
    }
    BackgroundLoader::RemoveLockGlobal();
    ((TextureArena*)((char*)textureArena))->Save();
    if (!isLoaded) return 0;
    GameState* gameState = GameState::GetInstance();
    if (!gameState) return 0;
    Struct_0204a120_2* camera = func_020100cc((char*)gameState);
    if (!camera) return 0;
    InitKeyControlledCamera_020a2cf0(camera);
    SetKeyControlledCameraMode_020a3568((KeyControlledCamera_020a3568*)camera, 0);
    model->pName_c_ = menuEntry->pLabel_0_;
    return 1;
}
