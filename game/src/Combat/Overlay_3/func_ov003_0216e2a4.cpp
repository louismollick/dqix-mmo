#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct Struct_ov003_0216e2a4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov003_0216e2a4_2 {
    void *unknown_0_;
    Struct_ov003_0216e2a4 *pBGLayer_4_;
    char unknown_8_[0xc4 - 8];
    unsigned char id_c4_;
    char unknown_c5_[0xe0 - 0xc5];
};

struct Struct_ov003_0216e2a4_3 {
    char unknown_0_[0x98];
    Struct_ov003_0216e2a4 *pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[0xbc - 0xb3];
};

struct Struct_ov003_0216e2a4_4 {
    char unknown_0_;
    char state_1_;
    char step_2_;
    char unknown_3_[0x14 - 3];
    void *pCharacterData_14_;
    char unknown_18_[4];
    int loadTaskId_1c_;
    char unknown_20_[0x3c - 0x20];
    Struct_ov003_0216e2a4_3 *pWindowManager_3c_;
    Struct_ov003_0216e2a4 *pBGLayers_40_;
    Struct_ov003_0216e2a4_2 *pTextWindows_44_;
    char unknown_48_[0x60 - 0x48];
    int pMetatiles_60_;
    int pSpriteList_64_;
    char unknown_68_[0xa4 - 0x68];
    int pSpriteList_a4_;
    int pMetatiles_a8_;
    char unknown_ac_[0xb4 - 0xac];
    short metatileCount_b4_;
    char unknown_b6_[2];
    unsigned char isSubScreen_b8_;
    char unknown_b9_[0xbc - 0xb9];
    SafeAllocator spriteAllocator_bc_;
    SafeAllocator *pAllocator_d0_;
    void *pLayout_d4_;
    char unknown_d8_[4];
    char stringList_dc_[0x20];
};

struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;

extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8 *window, SafeAllocator *allocator,
                                                                           int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78 *windowManager,
                                                                                     TextWindow_0205cf78_2 *textWindows,
                                                                                     unsigned char textWindowCapacity);
extern "C" void LoadLayout_ov023_021e20f0(void *layout, SafeAllocator *allocator, void *fileData, unsigned int fileSize);

extern const unsigned char data_ov003_0217f5ba[2];
extern const unsigned char data_ov003_0217f5b8[2];
extern char gTopMenuBGPath_ov003_02180222[];
extern char gGuestListSpritePath_ov003_02180235[];
extern char gGuestListLayoutPath_ov003_02180249[];
extern char gGuestListStringPath_ov003_02180260[];
#if defined(jpn)
extern char gTopMenuBGPath_ov003_02180222[];
extern char gGuestListSpritePath_ov003_02180235[];
extern char gGuestListLayoutPath_ov003_02180249[];
extern char gGuestListStringPath_ov003_jpn_0217ea05[];
#endif
extern char gGuestListStringFileName_ov003_0218027a[];

// USA: LoadGuestList_ov003_0216e2a4
#if defined(jpn)
extern "C" ARM void LoadGuestList_ov003_0216e2a4(Struct_ov003_0216e2a4_4 *guestList) {
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();

    if (guestList->step_2_ == 0) {
        ((BGLayer*)((unsigned char *) &guestList->pBGLayers_40_[0]))->ConfigureTextMode(0);
        guestList->pBGLayers_40_[0].isSubScreen_1c_0_ = 0;
        guestList->pBGLayers_40_[0].bgIndex_1c_4_ = 1;
        ((BGLayer*)(&guestList->pBGLayers_40_[0]))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c *) &guestList->pBGLayers_40_[0]))->AllocateIndexBuffer((SafeAllocator*)(guestList->pAllocator_d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) &guestList->pBGLayers_40_[0]))->SetOffset(0, 0);
        BG1CNT = (BG1CNT & 0x43) | 0xd08;
        ((BGLayer*)((unsigned char *) &guestList->pBGLayers_40_[1]))->ConfigureTextMode(0);
        guestList->pBGLayers_40_[1].isSubScreen_1c_0_ = 0;
        guestList->pBGLayers_40_[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&guestList->pBGLayers_40_[1]))->SetPriority(1);
        ((BGLayer*)((BGLayer_0204b12c *) &guestList->pBGLayers_40_[1]))->AllocateIndexBuffer((SafeAllocator*)(guestList->pAllocator_d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) &guestList->pBGLayers_40_[1]))->SetOffset(0, 0);
        BG2CNT = (BG2CNT & 0x43) | 0xe08;
        guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov003_02180222, 0);
        guestList->step_2_ = 1;
    } else if (guestList->step_2_ == 1) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *bgInnerName;
            void *bgFileData;
            void *innerFiles[2];
            unsigned int bgFileSize;
            int innerLengths[2];
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &bgFileData, &bgFileSize);
            int bgNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) bgFileData));
            for (int i = 0; i < bgNumFiles; i++)
                innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *) bgFileData), i, (const char**)(&bgInnerName), (unsigned int*)(&innerLengths[i]));
            for (int i = 0; i < bgNumFiles; i++) {
                if (innerFiles[i] != 0) ((BGLayer*)guestList->pBGLayers_40_)->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)guestList->pAllocator_d0_, innerLengths[i]);
            }
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_                    = -1;
            ((BGLayer*)(&guestList->pBGLayers_40_[0]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2 *) &guestList->pBGLayers_40_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&guestList->pBGLayers_40_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2 *) &guestList->pBGLayers_40_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            guestList->pCharacterData_14_ = guestList->pAllocator_d0_->Allocate(0x2800);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *) &guestList->pTextWindows_44_[0], guestList->pAllocator_d0_, (int) guestList->pCharacterData_14_, 0x500);
            guestList->pTextWindows_44_[0].pBGLayer_4_ = &guestList->pBGLayers_40_[0];
            guestList->pTextWindows_44_[0].id_c4_      = 0;
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *) &guestList->pTextWindows_44_[1], guestList->pAllocator_d0_, (int) guestList->pCharacterData_14_, 0x500);
            guestList->pTextWindows_44_[1].pBGLayer_4_ = &guestList->pBGLayers_40_[1];
            guestList->pTextWindows_44_[1].id_c4_      = 0;
            Struct_ov003_0216e2a4_3 *windowManager = guestList->pWindowManager_3c_;
            windowManager->pBGLayers_98_    = guestList->pBGLayers_40_;
            windowManager->bgLayerCount_b2_         = 2;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *) guestList->pWindowManager_3c_,
                                                                                 (TextWindow_0205cf78_2 *) guestList->pTextWindows_44_, 2);
            guestList->isSubScreen_b8_ = 0;
            guestList->pMetatiles_a8_ = guestList->pMetatiles_60_;
            guestList->metatileCount_b4_ = 0xa;
            guestList->pSpriteList_a4_ = guestList->pSpriteList_64_;
            guestList->loadTaskId_1c_  = backgroundLoader->QueueLoadFile(gGuestListSpritePath_ov003_02180235, 0);
            guestList->step_2_  = 2;
        }
    } else if (guestList->step_2_ == 2) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *spriteInnerName;
            void *spriteFileData;
            unsigned int spriteFileSize;
            int spriteInnerLength;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &spriteFileData, &spriteFileSize);
            int spriteNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) spriteFileData));
            for (int i = 0; i < spriteNumFiles; i++) {
                void *spriteInnerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *) spriteFileData), i, (const char**)(&spriteInnerName), (unsigned int*)(&spriteInnerLength));
                ((OBJSpriteSet*)((char *) guestList + 0x68))->LoadFromNitroFile((void*)(spriteInnerFile), spriteInnerLength, (SafeAllocator*)(&guestList->spriteAllocator_bc_));
            }
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_ = -1;
            guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFile(gGuestListLayoutPath_ov003_02180249, 0);
            guestList->step_2_ = 3;
        }
    } else if (guestList->step_2_ == 3) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *layoutFileData;
            unsigned int layoutFileSize;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &layoutFileData, &layoutFileSize);
            LoadLayout_ov023_021e20f0(guestList->pLayout_d4_, guestList->pAllocator_d0_, layoutFileData, layoutFileSize);
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_ = -1;
            guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFile(gGuestListStringPath_ov003_jpn_0217ea05, 0);
            guestList->step_2_ = 4;
        }
    } else if (guestList->step_2_ == 4) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *stringFileData;
            unsigned int stringFileSize;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &stringFileData, &stringFileSize);
            ((StringList*)(guestList->stringList_dc_))->LoadFromMemory((SafeAllocator*)(guestList->pAllocator_d0_), (const void*)(stringFileData), stringFileSize);
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_  = -1;
            guestList->state_1_ = 2;
            guestList->step_2_  = 0;
        }
    }
}
#else
extern "C" ARM void LoadGuestList_ov003_0216e2a4(Struct_ov003_0216e2a4_4 *guestList) {
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();

    if (guestList->step_2_ == 0) {
        Struct_ov003_0216e2a4 *bgLayer = guestList->pBGLayers_40_;
        for (int i = 0; i < 2; i++) {
            ((BGLayer*)((unsigned char *) bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = data_ov003_0217f5ba[i];
            ((BGLayer*)(bgLayer))->SetPriority(data_ov003_0217f5b8[i]);
            ((BGLayer*)((BGLayer_0204b12c *) bgLayer))->AllocateIndexBuffer((SafeAllocator*)(guestList->pAllocator_d0_));
            ((BGLayer*)((BGLayer_02020cb8_5 *) bgLayer))->SetOffset(0, 0);
            bgLayer++;
        }
        BG1CNT      = (BG1CNT & 0x43) | 0xd08;
        BG2CNT      = (BG2CNT & 0x43) | 0xe08;
        guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov003_02180222, 0);
        guestList->step_2_ = 1;
    } else if (guestList->step_2_ == 1) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *bgInnerName;
            void *bgFileData;
            void *innerFiles[2];
            unsigned int bgFileSize;
            int innerLengths[2];
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &bgFileData, &bgFileSize);
            int bgNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) bgFileData));
            for (int i = 0; i < bgNumFiles; i++)
                innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *) bgFileData), i, (const char**)(&bgInnerName), (unsigned int*)(&innerLengths[i]));
            for (int i = 0; i < bgNumFiles; i++) {
                if (innerFiles[i] != 0) ((BGLayer*)guestList->pBGLayers_40_)->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)guestList->pAllocator_d0_, innerLengths[i]);
            }
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_                    = -1;
            Struct_ov003_0216e2a4 *clearedLayer = guestList->pBGLayers_40_;
            for (int i = 0; i < 2; i++) {
                ((BGLayer*)(clearedLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2 *) clearedLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
                clearedLayer++;
            }
            guestList->pCharacterData_14_          = guestList->pAllocator_d0_->Allocate(0x2800);
            Struct_ov003_0216e2a4_2 *textWindow = guestList->pTextWindows_44_;
            for (int i = 0; i < 2; i++) {
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *) textWindow, guestList->pAllocator_d0_,
                                                                           (int) guestList->pCharacterData_14_, 0x500);
                textWindow->pBGLayer_4_ = &guestList->pBGLayers_40_[i];
                textWindow->id_c4_      = 0;
                textWindow++;
            }
            Struct_ov003_0216e2a4_3 *windowManager = guestList->pWindowManager_3c_;
            windowManager->pBGLayers_98_    = guestList->pBGLayers_40_;
            windowManager->bgLayerCount_b2_         = 2;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *) guestList->pWindowManager_3c_,
                                                                                 (TextWindow_0205cf78_2 *) guestList->pTextWindows_44_, 2);
            guestList->isSubScreen_b8_ = 0;
            guestList->pMetatiles_a8_ = guestList->pMetatiles_60_;
            guestList->metatileCount_b4_ = 0x16;
            guestList->pSpriteList_a4_ = guestList->pSpriteList_64_;
            guestList->loadTaskId_1c_  = backgroundLoader->QueueLoadFile(gGuestListSpritePath_ov003_02180235, 0);
            guestList->step_2_  = 2;
        }
    } else if (guestList->step_2_ == 2) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *spriteInnerName;
            void *spriteFileData;
            unsigned int spriteFileSize;
            int spriteInnerLength;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &spriteFileData, &spriteFileSize);
            int spriteNumFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) spriteFileData));
            for (int i = 0; i < spriteNumFiles; i++) {
                void *spriteInnerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *) spriteFileData), i, (const char**)(&spriteInnerName), (unsigned int*)(&spriteInnerLength));
                ((OBJSpriteSet*)((char *) guestList + 0x68))->LoadFromNitroFile((void*)(spriteInnerFile), spriteInnerLength, (SafeAllocator*)(&guestList->spriteAllocator_bc_));
            }
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_ = -1;
            guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFile(gGuestListLayoutPath_ov003_02180249, 0);
            guestList->step_2_ = 3;
        }
    } else if (guestList->step_2_ == 3) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *layoutFileData;
            unsigned int layoutFileSize;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &layoutFileData, &layoutFileSize);
            LoadLayout_ov023_021e20f0(guestList->pLayout_d4_, guestList->pAllocator_d0_, layoutFileData, layoutFileSize);
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_ = -1;
            guestList->loadTaskId_1c_ = backgroundLoader->QueueLoadFileInGP2(gGuestListStringPath_ov003_02180260, gGuestListStringFileName_ov003_0218027a, 0);
            guestList->step_2_ = 4;
        }
    } else if (guestList->step_2_ == 4) {
        if (backgroundLoader->GetTaskStatus(guestList->loadTaskId_1c_) != 0) {
            void *stringFileData;
            unsigned int stringFileSize;
            backgroundLoader->GetLoadedFileByID(guestList->loadTaskId_1c_, &stringFileData, &stringFileSize);
            ((StringList*)(guestList->stringList_dc_))->LoadFromMemory((SafeAllocator*)(guestList->pAllocator_d0_), (const void*)(stringFileData), stringFileSize);
            backgroundLoader->RemoveTask(guestList->loadTaskId_1c_);
            guestList->loadTaskId_1c_  = -1;
            guestList->state_1_ = 2;
            guestList->step_2_  = 0;
        }
    }
}
#endif
