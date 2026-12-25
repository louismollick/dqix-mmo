#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/ColorEffects.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/GameStrings.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct Struct_ov003_0217cf10_6 {
#if defined(jpn)
    char unknown_0_[0x868];
    int isOpen_868_;
    char unknown_86c_[0x17e2 - 0x86c];
    unsigned char hasTextSound_17e2_;
#else
    char unknown1_0_[0x998];
    int isOpen_998_;
    char unknown_99c_[0x19b2 - 0x99c];
    unsigned char hasTextSound_19b2_;
#endif
};

struct Struct_ov003_0217cf10_7 {
    unsigned char unknown_0_[0xb48];
    unsigned int suiteGuestBits_b48_;
};

struct Struct_ov003_0217cf10_8 {
    unsigned char unknown_0_[0x1000];
    Struct_ov003_0217cf10_7 unknown_1000_;
};

struct Struct_ov003_0217cf10_9 {
#if defined(jpn)
    unsigned char unknown_0_[0x860];
#else
    unsigned char unknown1_0_[0x840];
#endif
    Struct_ov003_0217cf10_8 questersRest_840_;
};

static inline unsigned int inline_ov003_0217cf10(Struct_ov003_0217cf10_7 *arg0) { return arg0->suiteGuestBits_b48_; }
static inline bool inline_ov003_0217cf10_2(Struct_ov003_0217cf10_7 *arg0, unsigned int arg1) { return (inline_ov003_0217cf10(arg0) & arg1) != 0; }

struct Struct_ov003_0217cf10 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov003_0217cf10_2 {
    Struct_ov003_0217cf10_2 *unknown_0_;
    Struct_ov003_0217cf10 *pBGLayer_4_;
    char unknown_8_[0xc4 - 8];
    unsigned char id_c4_;
    char unknown_c5_[0xe0 - 0xc5];
};

struct Struct_ov003_0217cf10_3 {
    char unknown_0_[0x98];
    Struct_ov003_0217cf10 *pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
};

struct Struct_ov003_0217cf10_4 {
    char unknown_0_[0x3c];
    int pSpriteList_3c_;
    int pMetatiles_40_;
    char unknown_44_[0x4c - 0x44];
    unsigned short metatileCount_4c_;
    char unknown_4e_[0x50 - 0x4e];
    unsigned char isSubScreen_50_;
    char unknown_51_[0x54 - 0x51];
};

struct Struct_0201099c_3;

struct Struct_ov003_0217cf10_5 {
    unsigned char unknown_0_[4];
    unsigned char state_4_;
    signed char step_5_;
    char unknown_6_[0xc - 6];
    int loadTaskId_c_;
#if !defined(jpn)
    int windowWidth_10_;
#endif
    char unknown_14_[0x18 - 0x14];
    unsigned char roomNumbers_18_[0x18];
    unsigned char roomCount_30_;
    char unknown_31_;
    unsigned char pageCount_32_;
    char unknown_33_;
    int pMetatiles_34_;
    int pSpriteList_38_;
    Struct_ov003_0217cf10_4 spriteSet_3c_;
    Struct_ov003_0217cf10_3 *pWindowManager_90_;
    Struct_ov003_0217cf10 *pBGLayers_94_;
    Struct_ov003_0217cf10_2 *pTextWindow_98_;
    void *pCharacterData_9c_;
    SafeAllocator *pAllocator_a0_;
    SafeAllocator stringAllocator_a4_;
    SafeAllocator spriteAllocator_b8_;
    char stringList_cc_[8];
};

struct Struct_02018300_3;
struct SoundEffectManager_02108760;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;

extern "C" Struct_ov003_0217cf10_6 *GetMessageWindow_020421a0();
extern "C" Struct_ov003_0217cf10_9 *GetZone3D_02012fe4(void);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3 *object, int standStill);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_0217cf10_6 *window, const char *text, int arg2);
#else
extern "C" void StartMessage_0204500c(Struct_ov003_0217cf10_6 *window, const char *text, int arg2, int arg3);
#endif
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8 *window, SafeAllocator *allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78 *windowManager, TextWindow_0205cf78_2 *textWindows, unsigned char textWindowCapacity);
extern "C" int func_020420e8(const char *arg0, int arg1);

extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern char gRoomSelectSpritePath_ov003_02180c2c[];
extern char gTopMenuBGPath_ov003_02180c43[];
extern char gRoomSelectStringPath_ov003_02180c56[];
extern char gRoomSelectStringFileName_ov003_02180c6f[];
#if defined(jpn)
extern char data_ov003_0217ee58[];
extern char data_ov003_0217ee8c[];
extern char gRoomSelectSpritePath_ov003_jpn_0217eecc[];
extern char gTopMenuBGPath_ov003_jpn_0217eee3[];
extern char gRoomSelectStringPath_ov003_jpn_0217eef6[];
#endif

// USA: UpdateRoomSelectMenuLoad_ov003_0217cf10
#if defined(jpn)
extern "C" ARM void UpdateRoomSelectMenuLoad_ov003_0217cf10(Struct_ov003_0217cf10_5 *roomSelectMenu) {
    Struct_ov003_0217cf10_6 *messageWindow = GetMessageWindow_020421a0();
    GameState *gameState = GameState::GetInstance();
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov003_0217cf10_9 *zone = GetZone3D_02012fe4();
    Struct_ov003_0217cf10_8 *questersRest = &zone->questersRest_840_;
    int step = roomSelectMenu->step_5_;

    if (step == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3 *)gameState->GetUnknownGameObject(), 1);
        messageWindow->isOpen_868_ = 1;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        if (inline_ov003_0217cf10_2(&questersRest->unknown_1000_, 0xffffffff)) {
            StartMessage_0204500c(messageWindow, data_ov003_0217ee58, 0);
            messageWindow->hasTextSound_17e2_ = 0;
            messageWindow->isOpen_868_ = 1;
        } else {
            StartMessage_0204500c(messageWindow, data_ov003_0217ee8c, 0);
            messageWindow->hasTextSound_17e2_ = 0;
            messageWindow->isOpen_868_ = 1;
            roomSelectMenu->state_4_ = 1;
            roomSelectMenu->step_5_ = 0;
            return;
        }
        int roomCount = 1;
        for (int i = 1; i < 0x18; i++) {
            if (questersRest->unknown_1000_.suiteGuestBits_b48_ & (1 << i)) {
                roomSelectMenu->roomNumbers_18_[roomCount] = i;
                roomCount++;
            }
        }
        roomSelectMenu->roomCount_30_ = roomCount;
        roomSelectMenu->pageCount_32_ = (roomSelectMenu->roomCount_30_ - 1) / 6 + 1;
        roomSelectMenu->spriteSet_3c_.isSubScreen_50_ = 0;
        roomSelectMenu->spriteSet_3c_.pMetatiles_40_ = roomSelectMenu->pMetatiles_34_;
        roomSelectMenu->spriteSet_3c_.metatileCount_4c_ = 7;
        roomSelectMenu->spriteSet_3c_.pSpriteList_3c_ = roomSelectMenu->pSpriteList_38_;
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFile(gRoomSelectSpritePath_ov003_jpn_0217eecc, 0);
        roomSelectMenu->step_5_ = 1;
    } else if (step == 1) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        void *innerName;
        void *fileData;
        unsigned int fileSize;
        int innerLength;
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *)fileData));
        for (int i = 0; i < numFiles; i++) {
            void *innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
            ((OBJSpriteSet*)(&roomSelectMenu->spriteSet_3c_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&roomSelectMenu->spriteAllocator_b8_));
        }
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov003_jpn_0217eee3, 0);
        roomSelectMenu->step_5_ = 2;
    } else if (step == 2) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        ((BGLayer*)((unsigned char *)&roomSelectMenu->pBGLayers_94_[0]))->ConfigureTextMode(0);
        roomSelectMenu->pBGLayers_94_[0].isSubScreen_1c_0_ = 0;
        roomSelectMenu->pBGLayers_94_[0].bgIndex_1c_4_ = 1;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c *)&roomSelectMenu->pBGLayers_94_[0]))->AllocateIndexBuffer((SafeAllocator*)(roomSelectMenu->pAllocator_a0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *)&roomSelectMenu->pBGLayers_94_[0]))->SetOffset(0, 0);
        BG1CNT = (BG1CNT & 0x43) | 0xd08;
        ((BGLayer*)((unsigned char *)&roomSelectMenu->pBGLayers_94_[1]))->ConfigureTextMode(0);
        roomSelectMenu->pBGLayers_94_[1].isSubScreen_1c_0_ = 0;
        roomSelectMenu->pBGLayers_94_[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[1]))->SetPriority(1);
        ((BGLayer*)((BGLayer_0204b12c *)&roomSelectMenu->pBGLayers_94_[1]))->AllocateIndexBuffer((SafeAllocator*)(roomSelectMenu->pAllocator_a0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *)&roomSelectMenu->pBGLayers_94_[1]))->SetOffset(0, 0);
        BG2CNT = (BG2CNT & 0x43) | 0xe08;
        void *innerName;
        void *fileData;
        void *innerFiles[2];
        unsigned int fileSize;
        int innerLengths[2];
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *)fileData));
        for (int i = 0; i < numFiles; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
        }
        for (int i = 0; i < numFiles; i++) {
            if (innerFiles[i] != 0) {
                ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)roomSelectMenu->pAllocator_a0_, innerLengths[i]);
            }
        }
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *)&roomSelectMenu->pBGLayers_94_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *)&roomSelectMenu->pBGLayers_94_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        roomSelectMenu->pCharacterData_9c_ = roomSelectMenu->pAllocator_a0_->Allocate(0x2800);
        SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *)roomSelectMenu->pTextWindow_98_, roomSelectMenu->pAllocator_a0_, (int)roomSelectMenu->pCharacterData_9c_, 0x800);
        roomSelectMenu->pTextWindow_98_->pBGLayer_4_ = roomSelectMenu->pBGLayers_94_;
        roomSelectMenu->pTextWindow_98_->id_c4_ = 0;
        Struct_ov003_0217cf10_3 *windowManager = roomSelectMenu->pWindowManager_90_;
        windowManager->pBGLayers_98_ = roomSelectMenu->pBGLayers_94_;
        windowManager->bgLayerCount_b2_ = 2;
        SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *)roomSelectMenu->pWindowManager_90_, (TextWindow_0205cf78_2 *)roomSelectMenu->pTextWindow_98_, 1);
        BG0CNT = (BG0CNT & ~3) | 3;
        BG1CNT = (BG1CNT & ~3) | 1;
        BG2CNT = (BG2CNT & ~3) | 2;
        BG3CNT = (BG3CNT & ~3) | 0;
        ColorEffect_ConfigureAlphaBlend(0x04000050, 4, 1, 10, 6);
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFile(gRoomSelectStringPath_ov003_jpn_0217eef6, 0);
        roomSelectMenu->step_5_ = 3;
    } else if (step == 3) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        void *fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        roomSelectMenu->stringAllocator_a4_.Reset();
        ((StringList*)(roomSelectMenu->stringList_cc_))->LoadFromMemory((SafeAllocator*)(&roomSelectMenu->stringAllocator_a4_), (const void*)(fileData), fileSize);
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        roomSelectMenu->state_4_ = 2;
        roomSelectMenu->step_5_ = 0;
    }
}
#else
extern "C" ARM void UpdateRoomSelectMenuLoad_ov003_0217cf10(Struct_ov003_0217cf10_5 *roomSelectMenu) {
    Struct_ov003_0217cf10_6 *messageWindow = GetMessageWindow_020421a0();
    GameState *gameState = GameState::GetInstance();
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov003_0217cf10_9 *zone = GetZone3D_02012fe4();
    int step = roomSelectMenu->step_5_;

    if (step == 0) {
        Struct_ov003_0217cf10_8 *questersRest = &zone->questersRest_840_;
        DisablePlayerControl_020397cc((Struct_02018300_3 *)gameState->GetUnknownGameObject(), 1);
        messageWindow->isOpen_998_ = 1;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        if (inline_ov003_0217cf10_2(&questersRest->unknown_1000_, 0xffffffff)) {
            StartMessage_0204500c(messageWindow, GetGameString((eGameString)(0x42)), 0, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
        } else {
            StartMessage_0204500c(messageWindow, GetGameString((eGameString)(0x43)), 0, 0xe3);
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
            roomSelectMenu->state_4_ = 1;
            roomSelectMenu->step_5_ = 0;
            return;
        }
        int roomCount = 1;
        for (int i = 1; i < 0x18; i++) {
            if (questersRest->unknown_1000_.suiteGuestBits_b48_ & (1 << i)) {
                roomSelectMenu->roomNumbers_18_[roomCount] = i;
                roomCount++;
            }
        }
        roomSelectMenu->roomCount_30_ = roomCount;
        roomSelectMenu->pageCount_32_ = (roomSelectMenu->roomCount_30_ - 1) / 6 + 1;
        roomSelectMenu->spriteSet_3c_.isSubScreen_50_ = 0;
        roomSelectMenu->spriteSet_3c_.pMetatiles_40_ = roomSelectMenu->pMetatiles_34_;
        roomSelectMenu->spriteSet_3c_.metatileCount_4c_ = 7;
        roomSelectMenu->spriteSet_3c_.pSpriteList_3c_ = roomSelectMenu->pSpriteList_38_;
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFile(gRoomSelectSpritePath_ov003_02180c2c, 0);
        roomSelectMenu->step_5_ = 1;
    } else if (step == 1) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        void *innerName;
        void *fileData;
        unsigned int fileSize;
        int innerLength;
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *)fileData));
        for (int i = 0; i < numFiles; i++) {
            void *innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec *)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
            ((OBJSpriteSet*)(&roomSelectMenu->spriteSet_3c_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&roomSelectMenu->spriteAllocator_b8_));
        }
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov003_02180c43, 0);
        roomSelectMenu->step_5_ = 2;
    } else if (step == 2) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        ((BGLayer*)((unsigned char *)&roomSelectMenu->pBGLayers_94_[0]))->ConfigureTextMode(0);
        roomSelectMenu->pBGLayers_94_[0].isSubScreen_1c_0_ = 0;
        roomSelectMenu->pBGLayers_94_[0].bgIndex_1c_4_ = 1;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c *)&roomSelectMenu->pBGLayers_94_[0]))->AllocateIndexBuffer((SafeAllocator*)(roomSelectMenu->pAllocator_a0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *)&roomSelectMenu->pBGLayers_94_[0]))->SetOffset(0, 0);
        BG1CNT = (BG1CNT & 0x43) | 0xd08;
        ((BGLayer*)((unsigned char *)&roomSelectMenu->pBGLayers_94_[1]))->ConfigureTextMode(0);
        roomSelectMenu->pBGLayers_94_[1].isSubScreen_1c_0_ = 0;
        roomSelectMenu->pBGLayers_94_[1].bgIndex_1c_4_ = 2;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[1]))->SetPriority(1);
        ((BGLayer*)((BGLayer_0204b12c *)&roomSelectMenu->pBGLayers_94_[1]))->AllocateIndexBuffer((SafeAllocator*)(roomSelectMenu->pAllocator_a0_));
        ((BGLayer*)((BGLayer_02020cb8_5 *)&roomSelectMenu->pBGLayers_94_[1]))->SetOffset(0, 0);
        BG2CNT = (BG2CNT & 0x43) | 0xe08;
        void *innerName;
        void *fileData;
        void *innerFiles[2];
        unsigned int fileSize;
        int innerLengths[2];
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4 *)fileData));
        for (int i = 0; i < numFiles; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec *)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
        }
        for (int i = 0; i < numFiles; i++) {
            if (innerFiles[i] != 0) {
                ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)roomSelectMenu->pAllocator_a0_, innerLengths[i]);
            }
        }
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[0]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *)&roomSelectMenu->pBGLayers_94_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&roomSelectMenu->pBGLayers_94_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2 *)&roomSelectMenu->pBGLayers_94_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        roomSelectMenu->pCharacterData_9c_ = roomSelectMenu->pAllocator_a0_->Allocate(0x2800);
        SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8 *)roomSelectMenu->pTextWindow_98_, roomSelectMenu->pAllocator_a0_, (int)roomSelectMenu->pCharacterData_9c_, 0x800);
        roomSelectMenu->pTextWindow_98_->pBGLayer_4_ = roomSelectMenu->pBGLayers_94_;
        roomSelectMenu->pTextWindow_98_->id_c4_ = 0;
        Struct_ov003_0217cf10_3 *windowManager = roomSelectMenu->pWindowManager_90_;
        windowManager->pBGLayers_98_ = roomSelectMenu->pBGLayers_94_;
        windowManager->bgLayerCount_b2_ = 2;
        SetTextWindowArray_0205cf78((TextWindowManager_0205cf78 *)roomSelectMenu->pWindowManager_90_, (TextWindow_0205cf78_2 *)roomSelectMenu->pTextWindow_98_, 1);
        BG0CNT = (BG0CNT & ~3) | 3;
        BG1CNT = (BG1CNT & ~3) | 1;
        BG2CNT = (BG2CNT & ~3) | 2;
        BG3CNT = (BG3CNT & ~3) | 0;
        ColorEffect_ConfigureAlphaBlend(0x04000050, 4, 1, 10, 6);
        roomSelectMenu->loadTaskId_c_ = backgroundLoader->QueueLoadFileInGP2(gRoomSelectStringPath_ov003_02180c56, gRoomSelectStringFileName_ov003_02180c6f, 0);
        roomSelectMenu->step_5_ = 3;
    } else if (step == 3) {
        if (backgroundLoader->GetTaskStatus(roomSelectMenu->loadTaskId_c_) == 0) return;
        void *fileData;
        unsigned int fileSize;
        backgroundLoader->GetLoadedFileByID(roomSelectMenu->loadTaskId_c_, &fileData, &fileSize);
        roomSelectMenu->stringAllocator_a4_.Reset();
        ((StringList*)(roomSelectMenu->stringList_cc_))->LoadFromMemory((SafeAllocator*)(&roomSelectMenu->stringAllocator_a4_), (const void*)(fileData), fileSize);
        backgroundLoader->RemoveTask(roomSelectMenu->loadTaskId_c_);
        roomSelectMenu->loadTaskId_c_ = -1;
        int widestNameWidth = 0;
        for (int textId = 0x64; textId < 0x7c; textId++) {
            int nameWidth = 0;
            const char *roomName = ((StringList*)((Struct_0201099c_3 *)roomSelectMenu->stringList_cc_))->GetString((short)textId);
            if (roomName != 0) {
                nameWidth = func_020420e8(roomName, 0);
            }
            if (widestNameWidth < nameWidth) {
                widestNameWidth = nameWidth;
            }
        }
        roomSelectMenu->windowWidth_10_ = (widestNameWidth + 0x1b) & ~7;
        roomSelectMenu->windowWidth_10_ = roomSelectMenu->windowWidth_10_ >> 3;
        roomSelectMenu->windowWidth_10_ = ((roomSelectMenu->windowWidth_10_ + 1) & ~1) << 3;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        roomSelectMenu->state_4_ = 2;
        roomSelectMenu->step_5_ = 0;
    }
}
#endif
