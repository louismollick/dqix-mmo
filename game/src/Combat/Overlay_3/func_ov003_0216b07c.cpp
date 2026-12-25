#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/GameStrings.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov003_0216b07c_2 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov003_0216b07c_3 {
    void *unknown_0_;
    Struct_ov003_0216b07c_2 *pBGLayer_4_;
    char unknown_8_[0xc4 - 8];
    unsigned char id_c4_;
    char unknown_c5_[0xe0 - 0xc5];
};

struct Struct_ov003_0216b07c_5 {
    char unknown_0_[0x98];
    Struct_ov003_0216b07c_2 *pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[0xbc - 0xb3];
};

struct Struct_ov003_0216b07c_6 {
#if defined(jpn)
    char unknown_0_[0x28];
    char *pTextBuffer_28_;
    char unknown_2c_[0x868 - 0x2c];
    int isOpen_998_;
    int textSoundType_99c_;
    char unknown_870_[0x17e2 - 0x870];
#else
    char unknown1_0_[0x5c];
    char *pTextBuffer_5c_;
    char unknown_60_[0x998 - 0x60];
    int isOpen_998_;
    int textSoundType_99c_;
    char unknown_9a0_[0x19b2 - 0x9a0];
#endif
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov003_0216b07c {
    char unknown_0_[4];
    short state_4_;
    short step_6_;
    char unknown_8_[2];
    short entryMode_a_;
#if defined(jpn)
    char unknown_c_[0x10f4 - 0xc];
#else
    char unknown1_c_[0x1264 - 0xc];
#endif
    int pMetatiles_1264_;
    int pSpriteList_1268_;
    char unknown_126c_[0x12a8 - 0x126c];
    int pSpriteList_12a8_;
    int pMetatiles_12ac_;
    char unknown_12b0_[0x12b8 - 0x12b0];
    short metatileCount_12b8_;
    char unknown_12ba_[2];
    unsigned char isSubScreen_12bc_;
    char unknown_12bd_[0x12c0 - 0x12bd];
    Struct_ov003_0216b07c_5 *pWindowManager_12c0_;
    Struct_ov003_0216b07c_2 *pBGLayers_12c4_;
    Struct_ov003_0216b07c_3 *pTextWindows_12c8_;
    void *pCharacterData_12cc_;
    SafeAllocator *pAllocator_12d0_;
    char unknown_12d4_[0x12fc - 0x12d4];
    SafeAllocator allocators_12fc_[2];
    char unknown_1324_[0x13ea - 0x1324];
    unsigned char isFontLoadEnabled_13ea_;
    char unknown_13eb_;
    unsigned char flags_13ec_;
    char unknown_13ed_[0x13fc - 0x13ed];
    int loadTaskIds_13fc_[3];
};

struct Struct_02018300_3;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;

extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3 *object, int standStill);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void *func_0202ae18();
extern "C" int IsNotLocalWirelessGuest_0202c508();
extern "C" int IsLocalWirelessGuest_0202c540(void *wireless);
extern "C" void ClearMessageParams_02046380(void *window);
#if defined(jpn)
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2 *window, int index, char *text);
extern "C" void StartMessage_0204500c(void *window, const char *text, int arg2);
extern char data_ov003_0217e930[];
#else
extern "C" void StartMessage_0204500c(void *window, const char *text, int arg2, int arg3);
#endif
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8 *window, SafeAllocator *allocator,
                                                                           int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78 *windowManager,
                                                                                     TextWindow_0205cf78_2 *textWindows,
                                                                                     unsigned char textWindowCapacity);
extern "C" void *GetMessageWindow_020421a0();

struct Struct_ov003_0217f56c {
    const char *filenames_0_[3];
};
extern Struct_ov003_0217f56c data_ov003_0217f56c;
extern char data_ov003_02180198[];

struct Struct_ov003_0216b07c_4 {
    volatile unsigned short priority_0_0_ : 2;
    volatile unsigned short unknown_0_2_ : 14;
};

// USA: UpdateInnReceptionLoad_ov003_0216b07c
extern "C" ARM void UpdateInnReceptionLoad_ov003_0216b07c(Struct_ov003_0216b07c *reception) {
    Struct_ov003_0216b07c_6 *messageWindow   = (Struct_ov003_0216b07c_6 *) GetMessageWindow_020421a0();
    GameState *gameState         = GameState::GetInstance();
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();

    if (reception->step_6_ == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3 *) gameState->GetUnknownGameObject(), 1);
        ColorEffect_ConfigureAlphaBlend(0x4000050, 0x10, 1, 0x1f, 0);
        func_0202ae18();
        if (IsNotLocalWirelessGuest_0202c508() != 0 && *(short *) ((char *) gameState->GetUnknownGameObject() + 4) == 0) {
            if (reception->entryMode_a_ == 3) {
                messageWindow->isOpen_998_ = 1;
#if defined(jpn)
                AppendText_02042058(messageWindow->pTextBuffer_28_, data_ov003_0217e930);
                StartMessage_0204500c(messageWindow, messageWindow->pTextBuffer_28_, 0);
#else
                char *buffer      = messageWindow->pTextBuffer_5c_;
                AppendText_02042058(buffer, GetGameString((eGameString)(0x44)));
                ClearMessageParams_02046380(messageWindow);
                StartMessage_0204500c(messageWindow, messageWindow->pTextBuffer_5c_, 0, 0xe3);
#endif
                messageWindow->hasTextSound_19b2_ = 1;
                messageWindow->textSoundType_99c_  = 2;
                messageWindow->isOpen_998_  = 1;
            }
        } else {
            reception->isFontLoadEnabled_13ea_ = 1;
            reception->flags_13ec_ |= 1;
            reception->state_4_ = 3;
            reception->step_6_  = 0;
            return;
        }
        reception->allocators_12fc_[0].CreateTypeA(reception->pAllocator_12d0_->Allocate(0x3800), 0x3800);
        reception->allocators_12fc_[1].CreateTypeA(reception->pAllocator_12d0_->Allocate(0xc00), 0xc00);
        reception->allocators_12fc_[1].Reset();
        int i               = 0;
        reception->isSubScreen_12bc_      = 0;
        reception->pMetatiles_12ac_      = reception->pMetatiles_1264_;
        reception->metatileCount_12b8_      = 0xf;
        reception->pSpriteList_12a8_      = reception->pSpriteList_1268_;
        Struct_ov003_0217f56c filenameTable = data_ov003_0217f56c;
        int alloc            = 0;
        for (; i < 3; i++) {
            int loadTaskId;
#if defined(jpn)
            loadTaskId = backgroundLoader->QueueLoadFile(filenameTable.filenames_0_[i], (SafeAllocator *) alloc);
#else
            if (i == 0)
                loadTaskId = backgroundLoader->QueueLoadFileInGP2(data_ov003_02180198, filenameTable.filenames_0_[i], (SafeAllocator *) alloc);
            else
                loadTaskId = backgroundLoader->QueueLoadFile(filenameTable.filenames_0_[i], (SafeAllocator *) alloc);
#endif
            reception->loadTaskIds_13fc_[i] = loadTaskId;
        }
        reception->step_6_ = 1;
    }
    if (reception->step_6_ == 1) {
        for (int i = 0; i < 3; i++) {
            if (reception->loadTaskIds_13fc_[i] == -1) continue;
            if (backgroundLoader->GetTaskStatus(reception->loadTaskIds_13fc_[i]) != 0) {
                reception->step_6_ = i + 2;
                break;
            }
        }
    }
#if defined(jpn)
    if (reception->step_6_ == 2) {
        void *innerName;
        void *fileData;
        unsigned int fileSize;
        int innerLength;
        int loadTaskId = reception->loadTaskIds_13fc_[0];
#else
    if (reception->step_6_ == 4) {
        void *innerName;
        void *fileData;
        unsigned int fileSize;
        int innerLength;
        int loadTaskId = reception->loadTaskIds_13fc_[2];
#endif
        backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
        int numFiles            = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) fileData));
        SafeAllocator *alloc = &reception->allocators_12fc_[1];
        for (int i = 0; i < numFiles; i++) {
            void *innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
#if defined(jpn)
            ((OBJSpriteSet*)((char *) reception + 0x10fc))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(alloc));
#else
            ((OBJSpriteSet*)((char *) reception + 0x126c))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(alloc));
#endif
        }
        backgroundLoader->RemoveTask(loadTaskId);
#if defined(jpn)
        reception->loadTaskIds_13fc_[0] = -1;
#else
        reception->loadTaskIds_13fc_[2] = -1;
#endif
        reception->step_6_     = 1;
    }
#if defined(jpn)
    if (reception->step_6_ == 3) {
        ((BGLayer*)((unsigned char *) reception->pBGLayers_12c4_))->ConfigureTextMode(0);
        reception->pBGLayers_12c4_->isSubScreen_1c_0_ = 0;
        reception->pBGLayers_12c4_->bgIndex_1c_4_ = 1;
        ((BGLayer*)(reception->pBGLayers_12c4_))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c *) reception->pBGLayers_12c4_))->AllocateIndexBuffer((SafeAllocator*)(reception->pAllocator_12d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) reception->pBGLayers_12c4_))->SetOffset(0, 0);
        BG1CNT = (BG1CNT & 0x43) | 0xd08;
        ((BGLayer*)((unsigned char *) &reception->pBGLayers_12c4_[1]))->ConfigureTextMode(0);
        reception->pBGLayers_12c4_[1].isSubScreen_1c_0_ = 0;
        reception->pBGLayers_12c4_[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&reception->pBGLayers_12c4_[1]))->SetPriority(1);
        ((BGLayer*)((BGLayer_0204b12c *) &reception->pBGLayers_12c4_[1]))->AllocateIndexBuffer((SafeAllocator*)(reception->pAllocator_12d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) &reception->pBGLayers_12c4_[1]))->SetOffset(0, 0);
        BG2CNT = (BG2CNT & 0x43) | 0xe08;
        void *innerName;
        void *fileData;
        void *innerFiles[2];
        unsigned int fileSize;
        int innerLengths[2];
        int loadTaskId = reception->loadTaskIds_13fc_[1];
        backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) fileData));
        for (int i = 0; i < numFiles; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
        }
        for (int i = 0; i < numFiles; i++) {
            if (innerFiles[i] != 0) ((BGLayer*)reception->pBGLayers_12c4_)->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)reception->pAllocator_12d0_, innerLengths[i]);
        }
        backgroundLoader->RemoveTask(loadTaskId);
        reception->loadTaskIds_13fc_[1] = -1;
        ((BGLayer*)(reception->pBGLayers_12c4_))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *) reception->pBGLayers_12c4_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&reception->pBGLayers_12c4_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *) &reception->pBGLayers_12c4_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        reception->pCharacterData_12cc_ = reception->pAllocator_12d0_->Allocate(0x2800);
        SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *) reception->pTextWindows_12c8_, reception->pAllocator_12d0_, (int) reception->pCharacterData_12cc_, 0x400);
        reception->pTextWindows_12c8_->pBGLayer_4_ = reception->pBGLayers_12c4_;
        reception->pTextWindows_12c8_->id_c4_      = 0;
        Struct_ov003_0216b07c_5 *windowManager       = reception->pWindowManager_12c0_;
        windowManager->pBGLayers_98_          = reception->pBGLayers_12c4_;
        windowManager->bgLayerCount_b2_               = 2;
        SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *) reception->pWindowManager_12c0_, (TextWindow_0205cf78_2 *) reception->pTextWindows_12c8_, 1);
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[0].priority_0_0_ = 3;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[1].priority_0_0_ = 1;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[2].priority_0_0_ = 2;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[3].priority_0_0_ = 0;
        ColorEffect_ConfigureAlphaBlend(0x4000050, 4, 1, 0xa, 6);
        reception->step_6_ = 1;
    }
#else
    if (reception->step_6_ == 3) {
        Struct_ov003_0216b07c_2 *bgLayers = reception->pBGLayers_12c4_;
        ((BGLayer*)((unsigned char *) bgLayers))->ConfigureTextMode(0);
        bgLayers->isSubScreen_1c_0_ = 0;
        bgLayers->bgIndex_1c_4_ = 1;
        ((BGLayer*)(bgLayers))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c *) bgLayers))->AllocateIndexBuffer((SafeAllocator*)(reception->pAllocator_12d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) bgLayers))->SetOffset(0, 0);
        BG1CNT                     = (BG1CNT & 0x43) | 0xd08;
        Struct_ov003_0216b07c_2 *bgLayersForBG2 = reception->pBGLayers_12c4_;
        ((BGLayer*)((unsigned char *) &bgLayersForBG2[1]))->ConfigureTextMode(0);
        bgLayersForBG2[1].isSubScreen_1c_0_ = 0;
        bgLayersForBG2[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&bgLayersForBG2[1]))->SetPriority(1);
        ((BGLayer*)((BGLayer_0204b12c *) &bgLayersForBG2[1]))->AllocateIndexBuffer((SafeAllocator*)(reception->pAllocator_12d0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *) &bgLayersForBG2[1]))->SetOffset(0, 0);
        BG2CNT = (BG2CNT & 0x43) | 0xe08;
        void *innerName;
        void *fileData;
        void *innerFiles[2];
        unsigned int fileSize;
        int innerLengths[2];
        int loadTaskId = reception->loadTaskIds_13fc_[1];
        backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
        int numFiles  = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *) fileData));
        bgLayers = reception->pBGLayers_12c4_;
        for (int i = 0; i < numFiles; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *) fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
        }
        for (int i = 0; i < numFiles; i++) {
            if (innerFiles[i] != 0) ((BGLayer*)bgLayers)->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)reception->pAllocator_12d0_, innerLengths[i]);
        }
        backgroundLoader->RemoveTask(loadTaskId);
        reception->loadTaskIds_13fc_[1] = -1;
        ((BGLayer*)(bgLayers))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *) bgLayers))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        bgLayersForBG2 = reception->pBGLayers_12c4_;
        ((BGLayer*)(&bgLayersForBG2[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *) &bgLayersForBG2[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        reception->pCharacterData_12cc_          = reception->pAllocator_12d0_->Allocate(0x2800);
        Struct_ov003_0216b07c_3 *window = reception->pTextWindows_12c8_;
        SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *) window, reception->pAllocator_12d0_,
                                                                   (int) reception->pCharacterData_12cc_, 0x400);
        window->pBGLayer_4_    = reception->pBGLayers_12c4_;
        window->id_c4_         = 0;
        Struct_ov003_0216b07c_5 *windowManager = reception->pWindowManager_12c0_;
        windowManager->pBGLayers_98_    = reception->pBGLayers_12c4_;
        windowManager->bgLayerCount_b2_         = 2;
        SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *) reception->pWindowManager_12c0_,
                                                                             (TextWindow_0205cf78_2 *) reception->pTextWindows_12c8_, 1);
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[0].priority_0_0_ = 3;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[1].priority_0_0_ = 1;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[2].priority_0_0_ = 2;
        ((Struct_ov003_0216b07c_4 *) 0x4000008)[3].priority_0_0_ = 0;
        ColorEffect_ConfigureAlphaBlend(0x4000050, 4, 1, 0xa, 6);
        reception->step_6_ = 1;
    }
#endif
#if defined(jpn)
    if (reception->step_6_ == 4) {
        int loadTaskId = reception->loadTaskIds_13fc_[2];
        void *fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
        reception->allocators_12fc_[0].Reset();
        ((StringList*)((char *) reception + 0x11b4))->LoadFromMemory((SafeAllocator*)(&reception->allocators_12fc_[0]), (const void*)(fileData), fileSize);
        backgroundLoader->RemoveTask(loadTaskId);
        reception->loadTaskIds_13fc_[2] = -1;
#else
    if (reception->step_6_ == 2) {
        int loadTaskId = reception->loadTaskIds_13fc_[0];
        void *fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
        reception->allocators_12fc_[0].Reset();
        ((StringList*)((char *) reception + 0x1324))->LoadFromMemory((SafeAllocator*)(&reception->allocators_12fc_[0]), (const void*)(fileData), fileSize);
        backgroundLoader->RemoveTask(loadTaskId);
        reception->loadTaskIds_13fc_[0] = -1;
#endif
        reception->step_6_     = 1;
    }
    int isAllLoaded = 1;
    for (int i = 0; i < 3; i++) {
        if (reception->loadTaskIds_13fc_[i] != -1) {
            isAllLoaded = 0;
            break;
        }
    }
    if (isAllLoaded) {
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        reception->flags_13ec_ |= 1;
#if defined(jpn)
        SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, *(char **) ((char *) gameState->GetUnknownGameObject() + 0x134));
#endif
        void *wireless = func_0202ae18();
        if ((IsLocalWirelessOn_0202b7d8((int *) wireless) != 0 && IsLocalWirelessGuest_0202c540(wireless) != 0) ||
            *(short *) ((char *) gameState->GetUnknownGameObject() + 4) != 0)
        {
            reception->state_4_ = 3;
            reception->step_6_  = 0;
        } else if (reception->entryMode_a_ != 1 && reception->entryMode_a_ != 2) {
            reception->state_4_ = 2;
            reception->step_6_  = 0;
        } else {
            reception->isFontLoadEnabled_13ea_ = 1;
            reception->state_4_   = 5;
            reception->step_6_    = 0;
        }
    }
}
