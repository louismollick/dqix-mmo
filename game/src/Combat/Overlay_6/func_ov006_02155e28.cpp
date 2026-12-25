#include "Combat/MenuNodeChain.h"
#if defined(jpn)
#define R(j,u) (j)
#define func_0207f914 func_02080654
#define data_ov006_0215ff54 data_ov006_021612b8
#define data_ov006_0215ff64 data_ov006_021612c8
#define data_ov006_021600af data_ov006_0216140f
#define data_ov006_021600c4 data_ov006_02161424
#define data_ov006_021600d7 data_ov006_02161437
#define data_ov006_021600f7 data_ov006_02161454
#define data_ov006_0216010b data_ov006_02161468
#define data_ov006_02160125 data_ov006_02161482
#define data_ov006_0216013d data_ov006_0216149a
#define data_ov006_02160156 data_ov006_021614b3
#define data_ov006_02160172 data_ov006_021614cf
#define data_ov006_0216018b data_ov006_021614e8
#define data_ov006_02160190 data_ov006_021614ed
#define data_ov006_02160195 data_ov006_021614f2
#define data_ov006_0216019a data_ov006_021614f7
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;

struct BGLayer_02020cb8 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_[3];
};
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b010;

struct TextWindow_0204c7a8 {
    int unknown_0_;
    struct BGLayer_02020cb8* unknown_4_;
    unsigned char unknown_8_[0xe0 - 8];
};
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void SetTextWindowBuffers_0204c7a8(struct TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);

struct TextWindow_0207f7f0_2;
struct Struct_0207f914;
#if defined(jpn)
extern "C" void func_0207f914(struct Struct_0207f914* arg0, int arg1, int arg2);
#else
extern "C" void func_0207f914(struct Struct_0207f914* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" int UpdateMenuLayoutLoad_0207f9f4(void* menuLayout);
extern "C" void SetMenuLayoutWindowArray_0207f7f0(struct MenuLayout_0207f7f0* menuLayout, struct TextWindow_0207f7f0_2* windows, int windowCount);

struct Struct_ov006_02155e28 {
    short id_0_;
    unsigned char unknown_2_[0x14];
    unsigned char isShown_16_0_ : 1;
    unsigned char unknown_17_;
};
struct Struct_ov006_02155e28_2 {
    unsigned char unknown_0_[8];
    struct Struct_ov006_02155e28* pGroups_8_;
    unsigned char unknown_c_[8];
    unsigned short groupCount_14_;
};
extern "C" void ResetLayout_ov023_021e20c0(void* layout);
extern "C" void LoadLayout_ov023_021e20f0(void* layout, void* allocator, void* fileData, unsigned int fileSize);

struct Struct_ov003_0217d53c_4 {
    unsigned char unknown_0_[0xb3c];
    int questersRestLevel_b3c_;
};
extern "C" void* GetZone3D_02012fe4(void);
static inline struct Struct_ov003_0217d53c_4* inline_ov003_0216e714_2(void* arg0) {
    return (struct Struct_ov003_0217d53c_4*)((char*)arg0 + R(0x1860,0x1840));
}

extern "C" char* GetResources_0200fb8c(int* gameState);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
struct TextureVRAMArea_0203d028;
struct Struct_02040774_2;
extern "C" void SetObject3DPosition_020407b4(struct Struct_02040774_2* object, int x, int y, int z);
struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
extern "C" void SetObject3DPositionFromVector_02059f38(struct Struct_02059cfc_2* object, struct Struct_02059cfc_3* position);
extern "C" void InitKrakPotCamera_ov006_021542f4(void* camera);
struct Struct_ov006_0215426c;
extern "C" void func_ov006_0215426c(struct Struct_ov006_0215426c* arg0);
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* reg, int planeA, int planeB, int evA, int evB);
struct Struct_020dbf18 {
    unsigned char unknown_0_[0x10];
    int loadState_10_;
};
extern "C" void func_020dbf18(struct Struct_020dbf18* arg0, int arg1, int arg2, int arg3, int arg4);

struct Struct_ov006_0215ff54 { unsigned char priorities_0_[3]; };
struct Struct_ov006_0215ff64 { signed char letters_0_[8]; };

extern const char data_ov006_021600af[];
extern struct Struct_ov006_0215ff54 data_ov006_0215ff54;
extern const char data_ov006_021600c4[];
extern const char data_ov006_021600d7[];
extern const char data_ov006_021600f0[];
extern const char data_ov006_021600f7[];
extern struct Struct_ov006_0215ff64 data_ov006_0215ff64;
extern const char data_ov006_0216010b[];
extern const char data_ov006_02160125[];
extern const char data_ov006_0216013d[];
extern const char data_ov006_02160156[];
extern const char data_ov006_02160172[];
extern const char data_ov006_02160080[];
extern int data_ov006_02160380[3];
extern int data_ov006_02160380_dup[3];
extern const char data_ov006_0216018b[];
extern const char data_ov006_02160190[];
extern const char data_ov006_02160195[];
extern const char data_ov006_0216019a[];

struct Struct_ov006_02155e28_3 {
    unsigned char unknown_0_[0x40];
    int pMetatiles_40_;
    unsigned char unknown_44_[8];
    short metatileCount_4c_;
    unsigned char unknown_4e_[2];
    unsigned char isSubScreen_50_;
    unsigned char unknown_51_[3];
};

struct Struct_ov006_02155e28_4 {
#if !defined(jpn)
    unsigned char unknown_0_[0x180];
#endif
    SafeAllocator* pAllocators_180_;
    unsigned char unknown_184_[8];
    SafeAllocator effectAllocator_18c_;
    int pSavedCamera_1a0_;
    int pCharacterData_1a4_;
    unsigned char unknown_1a8_[0x20];
    struct Struct_ov006_02155e28_2* pLayout_1c8_;
    struct BGLayer_02020cb8* pBGLayers_1cc_;
    struct TextWindow_0204c7a8* pWindows_1d0_;
    struct MenuLayout_0207f7f0* pMenuLayout_1d4_;
    unsigned char unknown_1d8_[8];
    int pMetatiles_1e0_;
    struct Struct_ov006_02155e28_3 spriteSet_1e4_;
    Object3D objects_238_[5];
    unsigned char unknown_594_[0x5cc - 0x594];
    unsigned char camera_5cc_[0xad4 - 0x5cc];
    int loadTaskId_ad4_;
    int unknown_ad8_;
    unsigned char state_adc_;
    unsigned char step_add_;
    unsigned char unknown_ade_[4];
    unsigned short flags_ae2_;
    unsigned char unknown_ae4_[R(0x121c,0x12a0) - 0xae4];
    struct Struct_020dbf18 effectLoader_12a0_;
};

static inline SafeAllocator* inline_ov000_02166804(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// USA: LoadKrakPotMainScreen_ov006_02155e28
extern "C" ARM void LoadKrakPotMainScreen_ov006_02155e28(struct Struct_ov006_02155e28_4* krakPotMainScreen) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    unsigned char step = krakPotMainScreen->step_add_;

    if (step == 0) {
        ((OBJSpriteSet*)((char*)&krakPotMainScreen->spriteSet_1e4_))->Reset();
        krakPotMainScreen->spriteSet_1e4_.isSubScreen_50_ = 0;
        krakPotMainScreen->spriteSet_1e4_.pMetatiles_40_ = krakPotMainScreen->pMetatiles_1e0_;
        krakPotMainScreen->spriteSet_1e4_.metatileCount_4c_ = 0x11;
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_021600af, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 1) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* filename;
        void* pac;
        unsigned int fileSize;
        int length;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &pac, &fileSize);
        int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pac));
        SafeAllocator* allocators = krakPotMainScreen->pAllocators_180_;
        allocators->Reset();
        for (int i = 0; i < fileCount; i++) {
            void* fileData = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&length));
            if (fileData != NULL) {
                ((OBJSpriteSet*)(&krakPotMainScreen->spriteSet_1e4_))->LoadFromNitroFile((void*)(fileData), length, (SafeAllocator*)(allocators));
            }
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 2) {
        volatile unsigned short* bgControl = (volatile unsigned short*)0x400000a;
        bgControl[0] = (bgControl[0] & 0x43) | 0x1d00;
        bgControl[1] = (bgControl[1] & 0x43) | 0x1e00;
        bgControl[2] = (bgControl[2] & 0x43) | 0x1f08;
        SafeAllocator* alloc = &krakPotMainScreen->pAllocators_180_[2];
        alloc->Reset();
        struct Struct_ov006_0215ff54 layerPriorities = data_ov006_0215ff54;
        for (unsigned char i = 0; i < 2; i++) {
            struct BGLayer_02020cb8* layer = &krakPotMainScreen->pBGLayers_1cc_[i];
            ((BGLayer*)(layer))->Reset();
            layer->isSubScreen_1c_0_ = 0;
            layer->bgIndex_1c_4_ = i + 1;
            ((BGLayer*)((unsigned char*)layer))->ConfigureTextMode(0);
            ((BGLayer*)(layer))->SetPriority(layerPriorities.priorities_0_[i]);
            ((BGLayer*)((struct BGLayer_0204b12c*)layer))->AllocateIndexBuffer((SafeAllocator*)(alloc));
            ((BGLayer*)((struct BGLayer_02020cb8_5*)layer))->SetOffset(0, 0);
        }
        ((BGLayer*)((struct BGLayer_0204b010*)&krakPotMainScreen->pBGLayers_1cc_[0]))->PrepareIndexBuffer((void*)(NULL));
        ((BGLayer*)((struct BGLayer_0204b010*)&krakPotMainScreen->pBGLayers_1cc_[1]))->PrepareIndexBuffer((void*)(NULL));
        SafeAllocator* allocators = krakPotMainScreen->pAllocators_180_;
        allocators[3].Reset();
        for (unsigned char i = 0; i < 1; i++) {
            struct TextWindow_0204c7a8* textWindow = &krakPotMainScreen->pWindows_1d0_[i];
            InitTextWindow_0204c684(textWindow);
            SetTextWindowBuffers_0204c7a8(textWindow, &allocators[3], krakPotMainScreen->pCharacterData_1a4_, 0x1c0);
            textWindow->unknown_4_ = krakPotMainScreen->pBGLayers_1cc_;
        }
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_021600c4, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 3) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* filename;
        void* pac;
        unsigned int fileSize;
        int memberSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &pac, &fileSize);
        int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pac));
        SafeAllocator* allocators = krakPotMainScreen->pAllocators_180_;
        for (int i = 0; i < fileCount; i++) {
            void* fileData = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&memberSize));
            if (fileData != NULL) {
                ((BGLayer*)krakPotMainScreen->pBGLayers_1cc_)->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&allocators[2]), memberSize);
            }
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
        krakPotMainScreen->flags_ae2_ |= 1;
    } else if (step == 4) {
        volatile unsigned short* bgControl = (volatile unsigned short*)0x4000008;
        bgControl[0] = (bgControl[0] & ~3) | 2;
        bgControl[1] = (bgControl[1] & ~3) | 0;
        bgControl[2] = (bgControl[2] & ~3) | 1;
        bgControl[3] = (bgControl[3] & ~3) | 3;
        SafeAllocator* allocators = krakPotMainScreen->pAllocators_180_;
        allocators[4].Reset();
        ResetMenuLayout_0207f84c(krakPotMainScreen->pMenuLayout_1d4_);
        func_0207f914((struct Struct_0207f914*)krakPotMainScreen->pMenuLayout_1d4_, (int)&allocators[4],
#if defined(jpn)
                                            (int)data_ov006_021600d7);
#else
                                            (int)data_ov006_021600d7, (int)data_ov006_021600f0);
#endif
        krakPotMainScreen->step_add_++;
    } else if (step == 5) {
        int loadStatus = UpdateMenuLayoutLoad_0207f9f4(krakPotMainScreen->pMenuLayout_1d4_);
        if (loadStatus == 0) {
            krakPotMainScreen->step_add_++;
        }
        if (loadStatus < 0) {
            krakPotMainScreen->state_adc_ = 2;
        }
    } else if (step == 6) {
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_021600f7, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 7) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL) {
            SafeAllocator* allocators = krakPotMainScreen->pAllocators_180_;
            allocators[1].Reset();
            ResetLayout_ov023_021e20c0(krakPotMainScreen->pLayout_1c8_);
            LoadLayout_ov023_021e20f0(krakPotMainScreen->pLayout_1c8_, &allocators[1], fileData, fileSize);
            struct Struct_ov006_02155e28* group;
            struct Struct_ov006_02155e28* groups = krakPotMainScreen->pLayout_1c8_->pGroups_8_;
            if (groups == NULL) {
                group = NULL;
            } else {
                unsigned short groupCount = krakPotMainScreen->pLayout_1c8_->groupCount_14_;
                if (groupCount == 0) {
                    group = NULL;
                } else {
                    for (unsigned short i = 0; i < groupCount; i++) {
                        group = &groups[i];
                        if (group->id_0_ == 1) {
                            goto found;
                        }
                    }
                    group = NULL;
                }
            }
        found:
            if (group != NULL) {
                group->isShown_16_0_ = 0;
            }
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
        if (krakPotMainScreen->flags_ae2_ & 8) {
            krakPotMainScreen->step_add_ = 0x12;
        }
    } else if (step == 8) {
        int variantIndex = (signed char)inline_ov003_0216e714_2(GetZone3D_02012fe4())->questersRestLevel_b3c_;
        char filename[0x20];
        __clear(filename, 0x20);
        if (variantIndex < 1) {
            variantIndex = 1;
        }
        if (variantIndex > 6) {
            variantIndex = 6;
        }
        struct Struct_ov006_0215ff64 variantLetters = data_ov006_0215ff64;
        sprintf(filename, data_ov006_0216010b, variantLetters.letters_0_[variantIndex]);
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(filename, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 9) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL) {
            GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
            SafeAllocator* allocator = inline_ov000_02166804(gameResources, 0);
            allocator->Reset();
            ((TextureArena*)((struct TextureVRAMArea_0203d028*)gameResources->unknown_2cc_))->Reset();
            ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
            ObjectArchiveLoadInfo loadInfo;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            loadInfo.allocator = allocator;
            loadInfo.unk_10 = 1;
            krakPotMainScreen->objects_238_[0].LoadFromCHRArchive(&loadInfo);
            krakPotMainScreen->objects_238_[0].MaybeSetBCFGAnimation(0, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Save();
            SetObject3DPosition_020407b4((struct Struct_02040774_2*)&krakPotMainScreen->objects_238_[0], -0x3800, -0xb3b, 0x60a3);
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 10) {
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_02160125, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 11) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL) {
            GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
            SafeAllocator* allocator = inline_ov000_02166804(gameResources, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
            ObjectArchiveLoadInfo loadInfo;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            loadInfo.allocator = allocator;
            loadInfo.unk_10 = 1;
            krakPotMainScreen->objects_238_[1].LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            krakPotMainScreen->objects_238_[1].MaybeSetBCFGAnimation(0, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Save();
            krakPotMainScreen->objects_238_[1].SetScale(0x10a, 0x10a, 0x10a);
            SetObject3DPosition_020407b4((struct Struct_02040774_2*)&krakPotMainScreen->objects_238_[1], -0x41, -0xaac, 0x61f3);
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 12) {
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_0216013d, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 13) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL) {
            GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
            SafeAllocator* allocator = inline_ov000_02166804(gameResources, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
            ObjectArchiveLoadInfo loadInfo;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            loadInfo.allocator = allocator;
            loadInfo.unk_10 = 1;
            krakPotMainScreen->objects_238_[2].LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            krakPotMainScreen->objects_238_[2].MaybeSetBCFGAnimation(0, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Save();
            krakPotMainScreen->objects_238_[2].SetScale(0x10a, 0x10a, 0x10a);
            SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)&krakPotMainScreen->objects_238_[2], (struct Struct_02059cfc_3*)&krakPotMainScreen->objects_238_[1].position_);
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 14) {
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_02160156, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 15) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        GameResources* gameResources = GetGameResources();
        krakPotMainScreen->effectAllocator_18c_.CreateTypeA(gameResources->allocator_array_38[0].Allocate(0x8000), 0x8000);
        krakPotMainScreen->effectAllocator_18c_.Reset();
        ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL && krakPotMainScreen->effectAllocator_18c_.GetSignedAllocator() != NULL) {
            krakPotMainScreen->objects_238_[3].Initialize();
            ObjectArchiveLoadInfo loadInfo;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            loadInfo.allocator = &krakPotMainScreen->effectAllocator_18c_;
            loadInfo.unk_10 = 1;
            krakPotMainScreen->objects_238_[3].LoadFromCHRArchive(&loadInfo);
            krakPotMainScreen->objects_238_[3].SetScale(&krakPotMainScreen->objects_238_[1].GetScale());
            SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)&krakPotMainScreen->objects_238_[3], (struct Struct_02059cfc_3*)&krakPotMainScreen->objects_238_[1].position_);
            krakPotMainScreen->objects_238_[3].StopCurrentAnimation();
        }
        ((TextureArena*)(gameResources->unknown_2cc_))->Save();
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 16) {
        krakPotMainScreen->loadTaskId_ad4_ = backgroundLoader->QueueLoadFile(data_ov006_02160172, NULL);
        krakPotMainScreen->step_add_++;
    } else if (step == 17) {
        if (backgroundLoader->GetTaskStatus(krakPotMainScreen->loadTaskId_ad4_) == 0) return;
        void* fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(krakPotMainScreen->loadTaskId_ad4_, &fileData, &fileSize);
        if (fileData != NULL) {
            GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
            SafeAllocator* allocator = inline_ov000_02166804(gameResources, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Restore();
            ObjectArchiveLoadInfo loadInfo;
            loadInfo.fileData = fileData;
            loadInfo.unk_8 = fileSize;
            loadInfo.allocator = allocator;
            loadInfo.unk_10 = 1;
            Object3D* object = &krakPotMainScreen->objects_238_[4];
            object->LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
            object->MaybeSetBCFGAnimation(0, 0);
            ((TextureArena*)(gameResources->unknown_2cc_))->Save();
            object->SetScale(0x10a, 0x10a, 0x10a);
            SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)object, (struct Struct_02059cfc_3*)&krakPotMainScreen->objects_238_[1].position_);
            object->StopCurrentAnimation();
            object->MaybeSetRegularAnimation(data_ov006_02160080, 9);
            object->DisableFlag(0x1000);
            for (int i = 0; i < 3; i++) {
                data_ov006_02160380[i] = -1;
            }
            Model3D* model = krakPotMainScreen->objects_238_[4].pModel_;
            if (model != NULL) {
                data_ov006_02160380_dup[0] = model->GetBoneIndex(data_ov006_0216018b);
                data_ov006_02160380_dup[1] = model->GetBoneIndex(data_ov006_02160190);
                data_ov006_02160380_dup[2] = model->GetBoneIndex(data_ov006_02160195);
                Nitro3DRenderContext* context;
                if (!model->unknown_flags_a8_0_) {
                    context = NULL;
                } else {
                    context = &model->renderContext_;
                }
                if (context != NULL) {
                    Nitro3D_SetRenderHook(context, (void (*)(Nitro3DRenderCommandHandler*))func_ov006_0215426c, 0, 6, 3);
                }
            }
        }
        backgroundLoader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
        krakPotMainScreen->step_add_++;
    } else if (step == 18) {
        krakPotMainScreen->objects_238_[1].StopCurrentAnimation();
        krakPotMainScreen->objects_238_[2].StopCurrentAnimation();
        krakPotMainScreen->objects_238_[1].MaybeSetBCFGAnimation(0, 0);
        krakPotMainScreen->objects_238_[2].MaybeSetBCFGAnimation(0, 0);
        GameState* gameState = GameState::GetInstance();
        krakPotMainScreen->pSavedCamera_1a0_ = GetFollowCamera_020100f8((char*)gameState);
        InitKrakPotCamera_ov006_021542f4(krakPotMainScreen->camera_5cc_);
        SetCamera_020100c4(gameState, (int)krakPotMainScreen->camera_5cc_);
        struct MenuLayout_0207f7f0* menuLayout = krakPotMainScreen->pMenuLayout_1d4_;
        menuLayout->pBGLayers_2c_ = krakPotMainScreen->pBGLayers_1cc_;
        menuLayout->bgLayerCount_38_ = 2;
        SetMenuLayoutWindowArray_0207f7f0(krakPotMainScreen->pMenuLayout_1d4_, (struct TextWindow_0207f7f0_2*)krakPotMainScreen->pWindows_1d0_, 1);
        krakPotMainScreen->pMenuLayout_1d4_->windowBGIndex_3a_ = 1;
        volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
        *displayControl = (*displayControl & ~0x1f00) | 0x1f00;
        ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 4, 1, 10, 6);
        krakPotMainScreen->flags_ae2_ = krakPotMainScreen->flags_ae2_ | 0x1000;
        krakPotMainScreen->flags_ae2_ = krakPotMainScreen->flags_ae2_ & ~0x40;
        GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)gameState);
        func_020dbf18(&krakPotMainScreen->effectLoader_12a0_, (int)data_ov006_0216019a, (int)&krakPotMainScreen->pAllocators_180_[5],
                          (int)gameResources->unknown_2cc_, 0x18);
        krakPotMainScreen->step_add_++;
    } else if (step == 19) {
        if (krakPotMainScreen->effectLoader_12a0_.loadState_10_ == 2) {
            krakPotMainScreen->state_adc_ = 1;
            krakPotMainScreen->step_add_ = 0;
        }
    }
}
