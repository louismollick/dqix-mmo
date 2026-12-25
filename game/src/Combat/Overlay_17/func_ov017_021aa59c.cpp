#include "Combat/MenuNodeChain.h"
#include "Combat/MapDisplay.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/ColorEffects.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_02046c78 func_02047a98
#endif

struct AllocatorUnion;
struct Struct_0201bdac_4;
struct Struct_02046c78;
struct MusicManager_02109bf4_4;
struct Struct_02109bf4_3;
struct KeyRepeat_02081ee4;
struct RepeatedKey_02081ee4_2;
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct TextWindow_0204c7a8;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct Struct_0207f914;
struct MenuLayout_0207f7f0;
struct TextWindow_0207f7f0_2;
struct MenuLayout_0207fcb8;
struct MenuLayout_0207fd44_2;
struct MenuLayout_0207fd88;
struct KeyRepeat_02081f20_2;
struct Struct_ov017_021aa59c_4;
struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fc6c;
struct Struct_ov017_021aa59c_5;
struct Struct_ov017_021aa59c_6;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fe44;
struct GlobalFlags_02038598_4;
struct Queue_02038598_5;

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_020d6c00(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void ReleaseDeadPartyMenuTask_ov017_021aaf08(void* task);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int IsPartyDead_02086b98(struct Struct_0201bdac_4* party);
extern "C" void func_ov017_021ab010(void* arg0, int arg1);
extern "C" int func_02046c78(struct Struct_02046c78* arg0);
extern "C" void StopMusic_0209c678(struct MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void InitKeyRepeat_02081ee4(struct KeyRepeat_02081ee4* keyRepeat, struct RepeatedKey_02081ee4_2* repeatedKey);
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void SetTextWindowBuffers_0204c7a8(struct TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
#if defined(jpn)
extern "C" void func_02080654(struct Struct_0207f914* arg0, int arg1, int arg2);
#else
extern "C" void func_0207f914(struct Struct_0207f914* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" int UpdateMenuLayoutLoad_0207f9f4(void* menuLayout);
extern "C" void SetMenuLayoutWindowArray_0207f7f0(struct MenuLayout_0207f7f0* menuLayout, struct TextWindow_0207f7f0_2* windows, int windowCount);
extern "C" void ClearMenuLayoutBGScreenData_0207fcb8(struct MenuLayout_0207fcb8* menuLayout);
extern "C" void FlushMenuLayoutBGScreenData_0207fd44(struct MenuLayout_0207fd44_2* menuLayout);
extern "C" void CopyMenuLayoutBGScreenDataToVRAM_0207fd88(struct MenuLayout_0207fd88* menuLayout);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void func_ov017_021ab060(struct Struct_ov017_021aa59c_4* arg0);
extern "C" void* FindMenuLayoutWindow_02081da8(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void UpdateMenuLayoutWindows_0207fc6c(struct MenuLayout_0207fc6c* menuLayout, int ticks);
extern "C" void UpdateKeyRepeat_02081f20(void* keyRepeat, int elapsedFrames);
extern "C" int UpdateMenuLayoutCursor_020800fc(void* menuLayout, short* cursorTextId, short currentTextId, unsigned short key, unsigned char keyEvent, bool hasPages);
extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void* menuLayout, int windowId);
extern "C" int func_ov017_021ab0c0(struct Struct_ov017_021aa59c_5* arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void CloseMenuLayoutWindows_0207fe44(struct MenuLayout_0207fe44* menuLayout);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" int func_ov017_021ab1a4(struct Struct_ov017_021aa59c_6* arg0);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" unsigned char IsPartyWipedOut_02010750(char* gameState);
extern "C" void QueueShipPositionPacket_ov017_021d1a18(int shipZoneId, int shipFeatureId, int isShipAtSea, int arg3);
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);
extern "C" void RemoveFromQueue_02046a8c(struct Queue_02038598_5* queue, void* node);
extern "C" void ReviveDeadPartyAtReturnZone_02010604(GameState* gameState, int isFromBattle, int isGoldHalved, int zoneId);
extern "C" void SetPartyWipedOut_0201075c(char* gameState, unsigned char isWipedOut);
extern "C" void ResetMusic_0209c20c(struct Struct_02109bf4_3* manager);

extern AllocatorUnion gMainHeap_02114e20;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
#if defined(jpn)
extern char data_ov017_021d7ddc[];
extern char data_ov017_021d7def[];
#else
extern char data_ov017_021d7870[];
extern char data_ov017_021d7883[];
extern char data_ov017_021d789c[];
#endif

struct Struct_02109bf4_10 {
    char unknown_0_[0xd0];
};
extern Struct_02109bf4_10 gMusicManager_02109bf4;

struct Struct_ov017_021aa59c {
    unsigned short key_0_;
    unsigned char event_2_;
};

struct Struct_ov017_021aa59c_2 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    char unknown_2_[0x27c2];
#else
    char unknown1_2_[0x2782];
#endif
    short shipFeatureId_2784_;
    short shipZoneId_2786_;
    unsigned char isShipAtSea_2788_;
};

struct Struct_ov017_021aa59c_3 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    void* pCharacterData_8_;
    int savedMainScreenLayers_c_;
    char unknown_10_[4];
    int step_14_;
    MenuLayout_0207f7f0* pMenuLayout_18_;
    BGLayer_02020cb8* pBGLayers_1c_;
    TextWindow_0207f7f0_2* pTextWindows_20_;
    SafeAllocator allocator_24_;
    int cursorMoveFlags_38_;
    void* pKeyRepeat_3c_;
    Struct_ov017_021aa59c* pRepeatedKey_40_;
    short* pCursorTextId_44_;
    short windowId_48_;
    short unknown_4a_;
    short cursorTextId_4c_;
    short currentTextId_4e_;
    int loadTaskId_50_;
    char unknown_54_[0x10];
    int isReturningToChurch_64_;
};

// USA: UpdateDeadPartyMenuTask_ov017_021aa59c
extern "C" ARM void UpdateDeadPartyMenuTask_ov017_021aa59c(Struct_ov017_021aa59c_3* task, Queue_02038598_5* queue) {
    GameResources* gameResources;
    Struct_ov017_021aa59c_2* zone;
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    gameResources = GetGameResources();
    GetMessageWindow_020421a0();
    Struct_02046c78* taskQueue = (Struct_02046c78*)gameResources->unknown_ptr_array_36fc[0];
    zone = (Struct_ov017_021aa59c_2*)GetZone3D_02012fe4();
    unsigned int* globalFlags = (unsigned int*)func_020d6c00();

    if (task->step_14_ < 6 && (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0 || gameResources->unknown_42e2_ != 0)) {
        ReleaseDeadPartyMenuTask_ov017_021aaf08(task);
        task->isFinished_1_ = 1;
        return;
    }
    if (!IsPartyDead_02086b98((Struct_0201bdac_4*)GetParty_02010828(gameState))) {
        func_ov017_021ab010(task, 1);
        return;
    }
    if (func_02046c78(taskQueue) > 1) {
        ReleaseDeadPartyMenuTask_ov017_021aaf08(task);
        task->isFinished_1_ = 1;
        return;
    }

    StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int step = task->step_14_;
    if (step == 0) {
        ReleaseFileTablesForSpace_020a0cc4(0x7800);
        void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x7800);
        if (block == NULL) {
            LoadFileTables_020a0c0c();
            ReleaseDeadPartyMenuTask_ov017_021aaf08(task);
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_24_.CreateTypeA(block, 0x7800);
        task->allocator_24_.Reset();
        task->pCharacterData_8_ = task->allocator_24_.Allocate(0x1400);
        task->pTextWindows_20_ = (TextWindow_0207f7f0_2*)task->allocator_24_.Allocate(0x1c0);
        task->pBGLayers_1c_ = (BGLayer_02020cb8*)task->allocator_24_.Allocate(0x40);
#if defined(jpn)
        task->pMenuLayout_18_ = (MenuLayout_0207f7f0*)task->allocator_24_.Allocate(0x34);
#else
        task->pMenuLayout_18_ = (MenuLayout_0207f7f0*)task->allocator_24_.Allocate(0x40);
#endif
        task->pKeyRepeat_3c_ = task->allocator_24_.Allocate(0xc);
        task->pRepeatedKey_40_ = (Struct_ov017_021aa59c*)task->allocator_24_.Allocate(4);
        InitKeyRepeat_02081ee4((KeyRepeat_02081ee4*)task->pKeyRepeat_3c_, (RepeatedKey_02081ee4_2*)task->pRepeatedKey_40_);

        BGLayer_02020cb8* bgLayer = task->pBGLayers_1c_;
        for (int i = 0; i < 2; i++) {
            ((BGLayer*)((BGLayer_02020cb8*)bgLayer))->Reset();
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = i + 1;
            ((BGLayer*)(bgLayer))->SetPriority(i);
            ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&task->allocator_24_));
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
            bgLayer++;
        }

        TextWindow_0207f7f0_2* textWindow = task->pTextWindows_20_;
        for (unsigned char i = 0; i < 2; i++) {
            InitTextWindow_0204c684(textWindow);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &task->allocator_24_, (int)task->pCharacterData_8_, 0x800);
            textWindow->pBGLayer_4_ = task->pBGLayers_1c_;
            textWindow++;
        }

        BG1CNT = (BG1CNT & 0x43) | 0x1e00;
        BG2CNT = (BG2CNT & 0x43) | 0x1f00;
        ColorEffect_ConfigureAlphaBlend(0x04000050, 4, 1, 10, 6);
#if defined(jpn)
        task->loadTaskId_50_ = backgroundLoader->QueueLoadFile(data_ov017_021d7ddc, NULL);
#else
        task->loadTaskId_50_ = backgroundLoader->QueueLoadFile(data_ov017_021d7870, NULL);
#endif
        task->step_14_ = 1;
    } else if (step == 1) {
        if (backgroundLoader->GetTaskStatus(task->loadTaskId_50_) != 0) {
            void* fileName;
            void* pacFile;
            unsigned int pacFileSize;
            backgroundLoader->GetLoadedFileByID(task->loadTaskId_50_, &pacFile, &pacFileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
            BGLayer_02020cb8* bgLayer = task->pBGLayers_1c_;
            for (int i = 0; i < fileCount; i++) {
                int graphicsFileSize;
                void* graphicsFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)(&graphicsFileSize));
                ((BGLayer*)bgLayer)->ProcessGraphicsFile((const void*)graphicsFile, (SafeAllocator*)NULL, graphicsFileSize);
            }
            backgroundLoader->RemoveTask(task->loadTaskId_50_);
            task->loadTaskId_50_ = -1;
            ResetMenuLayout_0207f84c(task->pMenuLayout_18_);
#if defined(jpn)
            func_02080654((Struct_0207f914*)task->pMenuLayout_18_, (int)&task->allocator_24_, (int)data_ov017_021d7def);
#else
            func_0207f914((Struct_0207f914*)task->pMenuLayout_18_, (int)&task->allocator_24_, (int)data_ov017_021d7883, (int)data_ov017_021d789c);
#endif
            task->step_14_ = 2;
        }
    } else if (step == 2) {
        int loadResult = UpdateMenuLayoutLoad_0207f9f4(task->pMenuLayout_18_);
        if (loadResult == 0) {
            task->step_14_ = 3;
        }
        if (loadResult < 0) {
            task->step_14_ = 8;
        }
    } else if (step == 3) {
        MenuLayout_0207f7f0* menuLayout = task->pMenuLayout_18_;
        menuLayout->pBGLayers_2c_ = task->pBGLayers_1c_;
        menuLayout->bgLayerCount_38_ = 2;
        SetMenuLayoutWindowArray_0207f7f0(menuLayout, task->pTextWindows_20_, 2);
        menuLayout->windowBGIndex_3a_ = 1;
        ClearMenuLayoutBGScreenData_0207fcb8((MenuLayout_0207fcb8*)menuLayout);
        FlushMenuLayoutBGScreenData_0207fd44((MenuLayout_0207fd44_2*)menuLayout);
        CopyMenuLayoutBGScreenDataToVRAM_0207fd88((MenuLayout_0207fd88*)menuLayout);
        BG0CNT = (BG0CNT & ~3) | 2;
        BG1CNT = BG1CNT & ~3;
        BG2CNT = (BG2CNT & ~3) | 1;
        BG3CNT = (BG3CNT & ~3) | 3;
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        task->step_14_ = 4;
    } else if (step == 4) {
        task->windowId_48_ = 0;
        task->cursorTextId_4c_ = 0;
        task->currentTextId_4e_ = 0;
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)task->pKeyRepeat_3c_);
        task->pCursorTextId_44_ = NULL;
        OpenMenuLayoutWindow_020813ec(task->pMenuLayout_18_, task->windowId_48_);
        func_ov017_021ab060((Struct_ov017_021aa59c_4*)task);
        task->step_14_ = 5;
    } else if (step == 5) {
        bool isResurrectionChosen = false;
        bool isMenuClosing = false;
        void* menuWindow;
        MenuLayout_0207f7f0* menuLayout = task->pMenuLayout_18_;
        menuWindow = FindMenuLayoutWindow_02081da8((MenuLayout_0207fdcc_2*)menuLayout, task->windowId_48_);
        if (menuLayout != NULL) {
            if (menuWindow != NULL) {
                int tickCount = gameState->GetTickCount();
                UpdateMenuLayoutWindows_0207fc6c((MenuLayout_0207fc6c*)menuLayout, tickCount);
                task->pCursorTextId_44_ = &task->cursorTextId_4c_;
                if (task->pCursorTextId_44_ != NULL) {
                    UpdateKeyRepeat_02081f20(task->pKeyRepeat_3c_, tickCount);
                    task->currentTextId_4e_ = *task->pCursorTextId_44_;
                    task->cursorMoveFlags_38_ = UpdateMenuLayoutCursor_020800fc(menuLayout, task->pCursorTextId_44_, task->currentTextId_4e_, task->pRepeatedKey_40_->key_0_, task->pRepeatedKey_40_->event_2_, false);
                    menuLayout->cursorTextId_36_ = *task->pCursorTextId_44_;
                    if (task->cursorMoveFlags_38_ != 0) {
                        ClearMenuLayoutWindowHighlights_020804fc(menuLayout, task->windowId_48_);
                    }
                    if (task->currentTextId_4e_ != *task->pCursorTextId_44_ || g_touchInput.pressed_ != 0) {
                        OpenMenuLayoutWindow_020813ec(menuLayout, task->windowId_48_);
                        func_ov017_021ab060((Struct_ov017_021aa59c_4*)task);
                    }
                }
                if (func_ov017_021ab0c0((Struct_ov017_021aa59c_5*)task) != 0) {
                    if (task->currentTextId_4e_ != *task->pCursorTextId_44_) {
                        return;
                    }
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
                    ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)task->pKeyRepeat_3c_);
                    task->pCursorTextId_44_ = NULL;
                    if (task->cursorTextId_4c_ == 0) {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)task->pMenuLayout_18_);
                        SetGlobalFlags_020466e4(globalFlags, 0x200);
                    } else if (task->cursorTextId_4c_ == 1) {
                        isResurrectionChosen = true;
                    }
                } else if (func_ov017_021ab1a4((Struct_ov017_021aa59c_6*)task) != 0) {
                    isMenuClosing = true;
                }
            } else if (g_keyManager.TestKeysPressed(0x401) != 0 || g_touchInput.pressed_ != 0) {
                OpenMenuLayoutWindow_020813ec(menuLayout, task->windowId_48_);
                func_ov017_021ab060((Struct_ov017_021aa59c_4*)task);
                ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x200);
            }
        }
        if (IsPartyWipedOut_02010750((char*)gameState) != 0 || isResurrectionChosen) {
            task->step_14_ = 6;
            isMenuClosing = true;
            task->isReturningToChurch_64_ = true;
        }
        if (isMenuClosing && menuLayout != NULL && menuWindow != NULL) {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)task->pMenuLayout_18_);
            SetGlobalFlags_020466e4(globalFlags, 0x200);
        }
    } else if (step == 6) {
        if (zone->currentZoneID_0_ == 10000) {
            QueueShipPositionPacket_ov017_021d1a18(zone->shipZoneId_2786_, zone->shipFeatureId_2784_, zone->isShipAtSea_2788_, 1);
        }
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x200000);
        SetBrightness(gameResources, -16, 120);
        task->step_14_ = 7;
    } else if (step == 7) {
        if (IsBrightnessTransitionActive(gameResources) != 0) {
            task->step_14_ = 8;
        }
    } else if (step == 8) {
        if (IsBrightnessTransitionActive(gameResources) == 0) {
            if (IsTypeInQueue_02046b60(queue, 0x40) != 0) {
                RemoveFromQueue_02046a8c(queue, gameResources->unknown_ptr_array_3afc[39]);
            }
            ReviveDeadPartyAtReturnZone_02010604(gameState, 0, IsPartyWipedOut_02010750((char*)gameState), 0);
            SetPartyWipedOut_0201075c((char*)gameState, 0);
            DISPCNT = (DISPCNT & ~0x1f00) | (task->savedMainScreenLayers_c_ << 8);
            LoadFileTables_020a0c0c();
            ResetMusic_0209c20c((Struct_02109bf4_3*)&gMusicManager_02109bf4);
            ReleaseDeadPartyMenuTask_ov017_021aaf08(task);
            task->isFinished_1_ = 1;
        }
    }
}
