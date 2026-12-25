#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Input/Input.h"
#include "Graphics/BGLayer.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

#if defined(jpn)
#define data_ov020_0218dc55 data_ov020_0218e496
#define data_ov020_0218dc65 data_ov020_0218e4a6
#endif

struct Struct_ov020_0218b710;
struct Struct_ov020_0218b710_2;
struct TextWindowManager_0205cfd4;
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
struct TextWindowManager_0205d2bc;
struct TextureVRAMArea_0203d028;
struct MessageWindow_02045cac;
struct MenuCursor_0205bcdc;
struct SoundEffectManager_0205e8ec;
struct Struct_0209c3b4_2;
struct OAMManager_0203bdb0;
struct Struct_ov020_0218b710_3;

extern "C" void WaitForVBlank_020c9820();
extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);
extern "C" int GetTitleState_0201201c(void* gameState);
extern "C" void SetTitleState_02012010(void* gameState, int state);
extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);
extern "C" void SetTitleIdleTimeoutEnabled_02012028(void* gameState, unsigned char isEnabled);
extern "C" void TurnOnMainDisplay_020c38d4();
extern "C" void SetSceneMainBrightnessWithDurationMs_ov020_0218d7ac(Struct_ov020_0218b710* scene, int brightness, int durationMs);
extern "C" void SetSceneSubBrightnessWithDurationMs_ov020_0218d800(Struct_ov020_0218b710_2* scene, int brightness, int durationMs);
extern "C" void Swap3DBuffers_020d86d0(int keepTranslucentOrder, int useWDepth);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void InitTextWindowManager_0205cfd4(TextWindowManager_0205cfd4* windowManager);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);
extern "C" char* GetMessageWindow_020421a0();
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendTextCenteredInWidth_02042084(char* buffer, char* text, int availableWidth, int arg3);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228* windowManager);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274* windowManager);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc* windowManager);
extern "C" void func_020bbcb4();
extern "C" void UpdateInput_02012efc();
void LockStagedTextureVRAMCopying();
void UpdateVRAMStagingVRAMBanks();
void UnlockStagedTextureVRAMCopying();
extern "C" void func_020440a4(void* arg0);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void ClearMessageGlyphs_02045cac(MessageWindow_02045cac* window);
extern "C" void InitChoiceList_0205c790(char* choiceList);
extern "C" int GetSaveHeaderStatus_020ab9c0(int isSecondCopy);
extern "C" void AddChoiceListEntry_0205cb74(char* choiceList, int text);
extern "C" void DrawMessageGlyphs_0204359c(void* window, int glyphCount);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(MenuCursor_0205bcdc* cursor, int index);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" void ResetSoundEffects_0205e8ec(SoundEffectManager_0205e8ec* manager);
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2* manager, int musicIndex);
extern "C" void ResetGeometryEngine_020c52e8();
extern "C" void CleanInvalidateOAMBuffers_0203bd88(void* arg0);
extern "C" void UploadOAMBuffers_0203bdb0(OAMManager_0203bdb0* oamManager);
extern "C" void DestroyBootScene_ov020_0218d8d8(Struct_ov020_0218b710_3* scene);

extern "C" int IsSceneBrightnessFading_ov020_0218d898(void* scene);
extern "C" void UpdateSceneBrightness_ov020_0218d644(void* scene);
extern "C" void UpdateSceneTimer_ov020_0218d854(void* scene);
extern "C" void SetBG1Control_ov020_0218c7bc(int, int, int, int, int);
extern "C" void LoadNintendoLogo_ov020_0218cd98(void* scene);
extern "C" void LoadSquareEnixAndMobiclipLogos_ov020_0218cf8c(void* scene);
extern "C" void LoadCompanyLogo_ov020_0218d32c(void* scene, int isSquareEnixLogo);
extern "C" void LoadBootMenuBackgrounds_ov020_0218c98c(void* scene);
extern "C" void func_ov020_0218c7f0(char* arg0, int arg1, int arg2);
extern "C" void UpdateDebugMenu_ov020_0218c840(void* scene);
extern "C" void InitTextWindow_0204c684(void* textWindow);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, char* text, int, int, int, int, int);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, char* text, int, int, int, int, int, int);
#endif
extern "C" void UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
extern "C" void InitMessageWindow_02042c68(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" void InitMessageGlyphs_020432c4(char* window);
extern "C" void func_0205cc50(void* arg0, int arg1, int arg2);
#if defined(jpn)
extern "C" void func_0205dfa8(void* arg0);
#endif
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" void UpdateMessageWindowSpriteLoad_02043368(char* window);
extern "C" void UpdateMessageWindowGraphics_020439b0(char* window, int arg1);
extern "C" char* func_0203bd08(void);
extern "C" void ResetMatrixStacks_020c5414(void);
extern "C" void UpdateSound_020bbd9c(void);
extern "C" void MapVRAMBanksToMainBG(int);
extern "C" void MapVRAMBanksToMainObj(int);
extern "C" void MapVRAMBanksToTextureImage(int);
extern "C" void MapVRAMBanksToTexturePalette(int);

extern AllocatorUnion gMainHeap_02114e20;
extern char gSoundEffectManager_02108760[];
extern char gMusicManager_02109bf4[];
extern char gTopMenuBGPath_ov020_0218dbdc[];
extern char gVersionDateFormat_ov020_0218dbef[];
extern char gVersionText_ov020_0218dbf5[];
extern char gVersionDateText_ov020_0218dbfc[];
extern char gSDKVersionLineFormat_ov020_0218dc08[];
extern char gSystemLibraryVersionLineFormat_ov020_0218dc1b[];
extern char gWifiLibraryVersionLineFormat_ov020_0218dc2b[];
extern char gCryptoLibraryVersionLineFormat_ov020_0218dc3f[];
extern char data_ov020_0218dc55[];
extern char data_ov020_0218dc65[];
extern char gGameTitleText_ov020_0218dc72[];
extern char gProjectNameText_ov020_0218dc82[];
extern char gCompanyNameText_ov020_0218dc91[];
extern char gQuickSaveDebugMenuEntries_ov020_0218da90[];
extern char gDebugMenuEntries_ov020_0218d9b0[];

struct Struct_ov020_0218b710_4 {
    unsigned char unknown_0_0_ : 4;
    unsigned char bgIndex_0_4_ : 4;
};

struct Struct_ov020_0218b710_5 {
    int state_0_;
    int frameCount_4_;
    char unknown_8_[0xc - 0x8];
    char choiceList_c_[0x2c - 0xc];
    char touchMenuCursor_2c_[0x7c - 0x2c];
    char keyMenuCursor_7c_[0xbc - 0x7c];
    unsigned char isTouchMenuCursorEnabled_bc_;
    unsigned char isKeyMenuCursorEnabled_bd_;
    char unknown_be_[0xc0 - 0xbe];
    short choiceListX_c0_;
    short choiceListY_c2_;
    short choiceListWidth_c4_;
    short choiceListHeight_c6_;
#if defined(jpn)
    char unknown_c8_[0x1d4 - 0xc8];
#else
    char unknown1_c8_[0x244 - 0xc8];
#endif
    char textureArena_244_[0x70];
    char windowManager_2b4_[0x98];
    void* pBGLayers_34c_;
    char unknown_350_[0x354 - 0x350];
    short nextWidth_354_;
    short nextHeight_356_;
    short nextX_358_;
    short nextY_35a_;
    short nextTextX_35c_;
    short nextTextY_35e_;
    short nextGlyphWidth_360_;
    short nextLineHeight_362_;
    char unknown_364_[0x365 - 0x364];
    unsigned char nextWindowId_365_;
    unsigned char bgLayerCount_366_;
    char unknown_367_[0x369 - 0x367];
    unsigned char unknown_369_;
    unsigned char unknown_36a_;
    char unknown_36b_[0x370 - 0x36b];
    char bgLayer_370_[0x1c];
    Struct_ov020_0218b710_4 screenAndBGIndex_38c_;
    char unknown_38d_[0x390 - 0x38d];
    char textWindow_390_[0x4];
    void* pBGLayer_394_;
    char unknown_398_[0x470 - 0x398];
    SafeAllocator allocator_470_;
    char unknown_484_[0x498 - 0x470 - sizeof(SafeAllocator)];
    void* pCharacterData_498_;
    char unknown_49c_[0x4e4 - 0x49c];
    int timerMs_4e4_;
    char unknown_4e8_[0x4fc - 0x4e8];
    int unknown_4fc_;
};

#if defined(jpn)
struct Struct_ov020_0218b710_6 {
    char unknown_0_[0x100];
};
struct Struct_ov020_0218b710_7 {
    char unknown_0_[0xe0];
};
#endif

static inline int inline_ov020_0218b710(Struct_ov020_0218b710_5* arg0) { return arg0->timerMs_4e4_ > 0; }

static inline int inline_ov020_0218b710_2(Struct_ov020_0218b710_5* arg0) { return arg0->unknown_4fc_ > 0; }

#define START_FADE(self, target, frames)                                               \
    SetSceneMainBrightnessWithDurationMs_ov020_0218d7ac((Struct_ov020_0218b710*)(self), (target), (frames)); \
    SetSceneSubBrightnessWithDurationMs_ov020_0218d800((Struct_ov020_0218b710_2*)(self), (target), (frames))

#define WAIT_FADE(self)                          \
    for (;;) {                                   \
        if (!inline_ov020_0218b710_2(self)) break;          \
        UpdateSceneBrightness_ov020_0218d644(self);               \
        WaitForVBlank_020c9820();                     \
        UpdateInput_02012efc();          \
        Swap3DBuffers_020d86d0(0, 1);     \
    }

#define WAIT_TIMER(self)                         \
    for (;;) {                                   \
        if (!inline_ov020_0218b710(self)) break;         \
        UpdateSceneTimer_ov020_0218d854(self);               \
        WaitForVBlank_020c9820();                     \
        UpdateInput_02012efc();          \
        Swap3DBuffers_020d86d0(0, 1);     \
    }

// USA: RunBootScene_ov020_0218b710
extern "C" ARM void RunBootScene_ov020_0218b710(Struct_ov020_0218b710_5* scene) {
    GameState* gameState = GameState::GetInstance();
    WaitForVBlank_020c9820();
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    if (GetTitleState_0201201c(gameState) == 1) {
        WriteBrightnessRegister_020c39a0((short*)0x400006c, 16);
        WriteBrightnessRegister_020c39a0((short*)0x400106c, 16);
    }
    TurnOnMainDisplay_020c38d4();
    *(volatile unsigned int*)0x4001000 |= 0x10000;

    if (GetTitleState_0201201c(gameState) == 1) {
        START_FADE(scene, -16, 2000);
        for (;;) {
            if (!IsSceneBrightnessFading_ov020_0218d898(scene)) break;
            UpdateSceneBrightness_ov020_0218d644(scene);
            WaitForVBlank_020c9820();
            Swap3DBuffers_020d86d0(0, 1);
        }
    }

    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    volatile unsigned short* bgControl = (volatile unsigned short*)0x4000008;
    bgControl[0] = bgControl[0] & ~0x3;
    bgControl[1] = (bgControl[1] & ~0x3) | 0x1;
    WaitForVBlank_020c9820();
    TurnOnMainDisplay_020c38d4();
    *(volatile unsigned int*)0x4001000 |= 0x10000;
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);

    if (GetGameMode_0200fb9c((char*)gameState) != 6) {
        scene->allocator_470_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x10000), 0x10000);
        scene->allocator_470_.Reset();
        InitTextWindowManager_0205cfd4((TextWindowManager_0205cfd4*)scene->windowManager_2b4_);
        ((BGLayer*)((BGLayer_02020cb8*)scene->bgLayer_370_))->Reset();
        InitTextWindow_0204c684(scene->textWindow_390_);
        MapVRAMBanksToMainBG(4);
        SetBG1Control_ov020_0218c7bc(0, 0, 1, 1, 0);
        ((BGLayer*)((unsigned char*)scene->bgLayer_370_))->ConfigureTextMode(0);
        scene->screenAndBGIndex_38c_.unknown_0_0_ = 0;
        scene->screenAndBGIndex_38c_.bgIndex_0_4_ = 1;
        ((BGLayer*)(scene->bgLayer_370_))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c*)scene->bgLayer_370_))->AllocateIndexBuffer((SafeAllocator*)(&scene->allocator_470_));
        ((BGLayer*)((BGLayer_02020cb8_5*)scene->bgLayer_370_))->SetOffset(0, 0);

        int taskID;
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        backgroundLoader->MaybeReset();
        taskID = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov020_0218dbdc, 0);
        for (;;) {
            if (backgroundLoader->GetTaskStatus(taskID) != 0) {
                void* filename;
                void* pac;
                unsigned int length;
                backgroundLoader->GetLoadedFileByID(taskID, &pac, &length);
                int entryCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
                for (int i = 0; i < entryCount; i++) {
                    int entryLength;
                    void* fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&entryLength));
                    if (fileData != 0) {
                        ((BGLayer*)scene->bgLayer_370_)->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&scene->allocator_470_), entryLength);
                    }
                }
                backgroundLoader->RemoveTask(taskID);
                ((BGLayer*)(scene->bgLayer_370_))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)scene->bgLayer_370_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
                scene->pCharacterData_498_ = scene->allocator_470_.Allocate(0x8000);
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)scene->textWindow_390_, &scene->allocator_470_, (int)scene->pCharacterData_498_, 0x800);
                scene->pBGLayer_394_ = scene->bgLayer_370_;
                scene->pBGLayers_34c_ = scene->bgLayer_370_;
                scene->bgLayerCount_366_ = 1;
                SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)scene->windowManager_2b4_, (TextWindow_0205cf78_2*)scene->textWindow_390_, 1);
                break;
            }
            backgroundLoader->RemoveAllLocks();
        }

        scene->nextWindowId_365_ = 1;
        scene->nextX_358_ = 0;
        scene->nextY_35a_ = 0;
        scene->nextTextX_35c_ = 0;
        scene->nextTextY_35e_ = 0;
        scene->nextWidth_354_ = 0x20;
        scene->nextHeight_356_ = 0x18;
        scene->nextGlyphWidth_360_ = 0xa;
        scene->nextLineHeight_362_ = 0xd;
        scene->unknown_369_ = 0;
        scene->unknown_36a_ = 1;

#if defined(jpn)
        char* buffer = *(char**)(GetMessageWindow_020421a0() + 0x28);
        memset(buffer, 0, 0x800);
#else
        char* buffer = *(char**)(GetMessageWindow_020421a0() + 0x5c);
        memset(buffer, 0, 0x960);
#endif
        char text[0x80] = {0};
        AppendPositionTag_02041a90(buffer, 4, 0x68);
        sprintf(text, gVersionDateFormat_ov020_0218dbef, gVersionText_ov020_0218dbf5, gVersionDateText_ov020_0218dbfc);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0x74);
        sprintf(text, gSDKVersionLineFormat_ov020_0218dc08, 4, 2, 0x7539);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0x80);
        sprintf(text, gSystemLibraryVersionLineFormat_ov020_0218dc1b, 0x13242d6);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0x8c);
        sprintf(text, gWifiLibraryVersionLineFormat_ov020_0218dc2b, 2, 1, 0x7533);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0x98);
        sprintf(text, gCryptoLibraryVersionLineFormat_ov020_0218dc3f, 2, 1, 0x7533);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0xa4);
        sprintf(text, data_ov020_0218dc55, 3, 1, 0x7536);
        AppendText_02042058(buffer, text);
        AppendPositionTag_02041a90(buffer, 4, 0xb0);
        sprintf(text, data_ov020_0218dc65, 3, 0, 0x7531);
        AppendText_02042058(buffer, text);
#if defined(jpn)
        AppendPositionTag_02041a90(buffer, 0x4e, 0x28);
        AppendText_02042058(buffer, gGameTitleText_ov020_0218dc72);
        AppendPositionTag_02041a90(buffer, 0x4b, 0x36);
        AppendText_02042058(buffer, gProjectNameText_ov020_0218dc82);
        AppendPositionTag_02041a90(buffer, 0x4b, 0x50);
        AppendText_02042058(buffer, gCompanyNameText_ov020_0218dc91);
#else
        AppendPositionTag_02041a90(buffer, 0, 0x28);
        AppendTextCenteredInWidth_02042084(buffer, gGameTitleText_ov020_0218dc72, 0x100, 0);
        AppendPositionTag_02041a90(buffer, 0, 0x36);
        AppendTextCenteredInWidth_02042084(buffer, gProjectNameText_ov020_0218dc82, 0x100, 0);
        AppendPositionTag_02041a90(buffer, 0, 0x50);
        AppendTextCenteredInWidth_02042084(buffer, gCompanyNameText_ov020_0218dc91, 0x100, 0);
#endif

#if defined(jpn)
        OpenTextWindow_0205d304(scene->windowManager_2b4_, buffer, 0, 0, 0, 1, 0);
#else
        OpenTextWindow_0205d304(scene->windowManager_2b4_, buffer, 0, 0, 0, 1, 0, 0);
#endif
        UpdateTextWindowManager_0205d0e0(scene->windowManager_2b4_, 1);
        UpdateTextWindowManager_0205d0e0(scene->windowManager_2b4_, 1);
        DrawTextWindows_0205d228((TextWindowManager_0205d228*)scene->windowManager_2b4_);
        FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)scene->windowManager_2b4_);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)scene->windowManager_2b4_);
        Swap3DBuffers_020d86d0(0, 1);
        WaitForVBlank_020c9820();
        TurnOnMainDisplay_020c38d4();
        volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
        *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x200;
        func_020bbcb4();
        Swap3DBuffers_020d86d0(0, 1);

        while (scene->state_0_ != -1) {
            UpdateInput_02012efc();
            if (g_keyManager.TestKeysPressed(1) || g_keyManager.TestKeysPressed(2) ||
                g_keyManager.TestKeysPressed(0x400) || g_keyManager.TestKeysPressed(0x800) ||
                g_touchInput.pressed_ != 0) {
                break;
            }
            WaitForVBlank_020c9820();
            WriteBrightnessRegister_020c39a0((short*)0x400006c, 0);
            Swap3DBuffers_020d86d0(0, 1);
        }

        void* block = scene->allocator_470_.GetSignedAllocator();
        scene->allocator_470_.Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
    }

    WaitForVBlank_020c9820();
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    volatile unsigned short* var15 = (volatile unsigned short*)0x4000008;
    volatile unsigned short* controlRegister = (volatile unsigned short*)0x400100a;
    var15[0] = (var15[0] & ~0x3) | 0x1;
    var15[1] = var15[1] & ~0x3;
    var15[2] = (var15[2] & ~0x3) | 0x2;
    var15[3] = (var15[3] & ~0x3) | 0x3;
    *(volatile unsigned short*)0x4001008 = *(volatile unsigned short*)0x4001008 & ~0x3;
    controlRegister[0] = (controlRegister[0] & ~0x3) | 0x1;
    controlRegister[1] = (controlRegister[1] & ~0x3) | 0x2;
    controlRegister[2] = (controlRegister[2] & ~0x3) | 0x3;

    LockStagedTextureVRAMCopying();
    MapVRAMBanksToTextureImage(1);
    InitializeTextureImageAllocation(1, 1);
    MapVRAMBanksToTexturePalette(0x60);
    InitializeTexturePaletteVRAMAllocation((unsigned int)((void*)0x8000), 1);
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();

    scene->allocator_470_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x10000), 0x10000);
    ((TextureArena*)(scene->textureArena_244_))->Initialize(0x4000, 0x400);
    char* messageWindow = GetMessageWindow_020421a0();
    InitMessageWindow_02042c68(messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    func_020440a4(messageWindow);
#if defined(jpn)
    *(char**)(messageWindow + 0x1c4c) = scene->textureArena_244_;
#else
    *(char**)(messageWindow + 0x1e28) = scene->textureArena_244_;
#endif
    ((TextureArena*)((TextureVRAMArea_0203d028*)scene->textureArena_244_))->Reset();
    ((TextureArena*)(scene->textureArena_244_))->Restore();
    InitMessageGlyphs_020432c4(messageWindow);
    ((TextureArena*)(scene->textureArena_244_))->Save();
    scene->state_0_ = 100;
    scene->frameCount_4_ = -1;

    if (GetGameMode_0200fb9c((char*)gameState) == 6) {
        if (GetTitleState_0201201c(gameState) == 0) {
#if defined(jpn)
            LoadSquareEnixAndMobiclipLogos_ov020_0218cf8c(scene);
            TurnOnMainDisplay_020c38d4();
            *(volatile unsigned int*)0x4001000 |= 0x10000;
            scene->timerMs_4e4_ = 2000;
            for (;;) {
                if (!inline_ov020_0218b710(scene)) break;
                UpdateSceneTimer_ov020_0218d854(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            START_FADE(scene, 0, 1500);
            scene->timerMs_4e4_ = 7000;
            for (;;) {
                if (!IsSceneBrightnessFading_ov020_0218d898(scene)) {
                    if (!inline_ov020_0218b710(scene)) break;
                    UpdateSceneTimer_ov020_0218d854(scene);
                    UpdateInput_02012efc();
                    if (scene->timerMs_4e4_ <= 2500) {
                        if (g_keyManager.TestKeysPressed(0xc0b) || g_touchInput.pressed_ != 0) break;
                    }
                }
                UpdateSceneBrightness_ov020_0218d644(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            START_FADE(scene, -16, 1000);
            WAIT_FADE(scene)
            scene->timerMs_4e4_ = 1000;
            WAIT_TIMER(scene)

            LoadCompanyLogo_ov020_0218d32c(scene, 0);
            TurnOnMainDisplay_020c38d4();
            *(volatile unsigned int*)0x4001000 |= 0x10000;
            SetSceneSubBrightnessWithDurationMs_ov020_0218d800((Struct_ov020_0218b710_2*)(scene), 0, 1500);
            scene->timerMs_4e4_ = 6000;
            for (;;) {
                if (!inline_ov020_0218b710_2(scene)) {
                    if (!inline_ov020_0218b710(scene)) break;
                    UpdateSceneTimer_ov020_0218d854(scene);
                    UpdateInput_02012efc();
                    if (g_keyManager.TestKeysPressed(0xc0b) || g_touchInput.pressed_ != 0) break;
                }
                UpdateSceneBrightness_ov020_0218d644(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            SetSceneSubBrightnessWithDurationMs_ov020_0218d800((Struct_ov020_0218b710_2*)(scene), -16, 1000);
            WAIT_FADE(scene)
            scene->timerMs_4e4_ = 1000;
            WAIT_TIMER(scene)
#else
            Set3DClearColorAndDepth_020c5588(0x7fff, 0x1f, 0x7fff, 0, 0);
            LoadNintendoLogo_ov020_0218cd98(scene);
            TurnOnMainDisplay_020c38d4();
            *(volatile unsigned int*)0x4001000 |= 0x10000;
            scene->timerMs_4e4_ = 2000;
            WAIT_TIMER(scene)

            START_FADE(scene, 0, 500);
            scene->timerMs_4e4_ = 3000;
            for (;;) {
                if (!inline_ov020_0218b710_2(scene)) {
                    if (!inline_ov020_0218b710(scene)) break;
                    UpdateSceneTimer_ov020_0218d854(scene);
                    UpdateInput_02012efc();
                }
                UpdateSceneBrightness_ov020_0218d644(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            START_FADE(scene, -16, 500);
            WAIT_FADE(scene)
            scene->timerMs_4e4_ = 1000;
            WAIT_TIMER(scene)

            LoadSquareEnixAndMobiclipLogos_ov020_0218cf8c(scene);
            TurnOnMainDisplay_020c38d4();
            *(volatile unsigned int*)0x4001000 |= 0x10000;
            START_FADE(scene, 0, 1500);
            scene->timerMs_4e4_ = 7000;
            for (;;) {
                if (!IsSceneBrightnessFading_ov020_0218d898(scene)) {
                    if (!inline_ov020_0218b710(scene)) break;
                    UpdateSceneTimer_ov020_0218d854(scene);
                    UpdateInput_02012efc();
                    if (scene->timerMs_4e4_ <= 2500) {
                        if (g_keyManager.TestKeysPressed(0xf0b) || g_touchInput.pressed_ != 0) break;
                    }
                }
                UpdateSceneBrightness_ov020_0218d644(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            START_FADE(scene, -16, 1000);
            WAIT_FADE(scene)
            scene->timerMs_4e4_ = 1000;
            WAIT_TIMER(scene)

            LoadCompanyLogo_ov020_0218d32c(scene, 0);
            TurnOnMainDisplay_020c38d4();
            *(volatile unsigned int*)0x4001000 |= 0x10000;
            START_FADE(scene, 0, 1500);
            scene->timerMs_4e4_ = 6000;
            for (;;) {
                if (!inline_ov020_0218b710_2(scene)) {
                    if (!inline_ov020_0218b710(scene)) break;
                    UpdateSceneTimer_ov020_0218d854(scene);
                    UpdateInput_02012efc();
                    if (g_keyManager.TestKeysPressed(0xf0b) || g_touchInput.pressed_ != 0) break;
                }
                UpdateSceneBrightness_ov020_0218d644(scene);
                WaitForVBlank_020c9820();
                Swap3DBuffers_020d86d0(0, 1);
            }
            START_FADE(scene, -16, 1000);
            WAIT_FADE(scene)
            scene->timerMs_4e4_ = 1000;
            WAIT_TIMER(scene)
            Set3DClearColorAndDepth_020c5588(0, 0x1f, 0x7fff, 0, 0);
#endif
        }
        SetTitleState_02012010(gameState, 5);
        SetGameMode_0200fb94((char*)gameState, 0);
        SetTitleIdleTimeoutEnabled_02012028(gameState, 1);
    } else {
        SetTitleState_02012010(gameState, 0);
        LoadBootMenuBackgrounds_ov020_0218c98c(scene);
        TurnOnMainDisplay_020c38d4();
        *(volatile unsigned int*)0x4001000 |= 0x10000;
        ClearMessageGlyphs_02045cac((MessageWindow_02045cac*)messageWindow);
        InitChoiceList_0205c790(scene->choiceList_c_);
        scene->isKeyMenuCursorEnabled_bd_ = 1;
        scene->isTouchMenuCursorEnabled_bc_ = 1;
#if defined(jpn)
        if (GetSaveHeaderStatus_020ab9c0(1) == 4) {
            Struct_ov020_0218b710_6 var18 = *(Struct_ov020_0218b710_6*)gQuickSaveDebugMenuEntries_ov020_0218da90;
            for (int var19 = 0; var19 < 8; var19++) {
                AddChoiceListEntry_0205cb74(scene->choiceList_c_, (int)(var18.unknown_0_ + var19 * 0x20));
                DrawMessageGlyphs_0204359c(messageWindow, 0x80);
                UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
            }
            func_ov020_0218c7f0(scene->choiceList_c_, 1, 8);
        } else {
            Struct_ov020_0218b710_7 var20 = *(Struct_ov020_0218b710_7*)gDebugMenuEntries_ov020_0218d9b0;
            for (int var21 = 0; var21 < 7; var21++) {
                AddChoiceListEntry_0205cb74(scene->choiceList_c_, (int)(var20.unknown_0_ + var21 * 0x20));
                DrawMessageGlyphs_0204359c(messageWindow, 0x80);
                UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
            }
            func_ov020_0218c7f0(scene->choiceList_c_, 1, 7);
        }
        scene->choiceListX_c0_ = 0x3e;
        scene->choiceListY_c2_ = 0x28;
        func_0205dfa8(scene->choiceList_c_);
#else
        if (GetSaveHeaderStatus_020ab9c0(1) == 4) {
            for (int i = 0; i < 8; i++) {
                AddChoiceListEntry_0205cb74(scene->choiceList_c_, (int)(gQuickSaveDebugMenuEntries_ov020_0218da90 + i * 0x20));
                DrawMessageGlyphs_0204359c(messageWindow, 0x10);
                UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
            }
            func_ov020_0218c7f0(scene->choiceList_c_, 1, 8);
        } else {
            for (int i = 0; i < 7; i++) {
                AddChoiceListEntry_0205cb74(scene->choiceList_c_, (int)(gDebugMenuEntries_ov020_0218d9b0 + i * 0x20));
                DrawMessageGlyphs_0204359c(messageWindow, 0x10);
                UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
            }
            func_ov020_0218c7f0(scene->choiceList_c_, 1, 7);
        }
        func_0205cc50(scene->choiceList_c_, 0, -4);
        int x = (0x100 - scene->choiceListWidth_c4_) >> 1;
        int y = (0xc0 - scene->choiceListHeight_c6_) >> 2;
        scene->choiceListX_c0_ = x;
        scene->choiceListY_c2_ = y;
        func_0205cc50(scene->choiceList_c_, 0, -4);
#endif
        SetTouchMenuCursorIndex_0205bcdc((MenuCursor_0205bcdc*)scene->touchMenuCursor_2c_, 0);
        SetMenuCursorIndex_0205bb04(scene->keyMenuCursor_7c_, 0);
        MapVRAMBanksToMainObj(2);

        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        char* messageWindow = GetMessageWindow_020421a0();
        for (;;) {
            UpdateMessageWindowSpriteLoad_02043368(messageWindow);
#if defined(jpn)
            if (((unsigned char*)messageWindow)[0x237] == 2) break;
#else
            if (((unsigned char*)messageWindow)[0x2e7] == 2) break;
#endif
            backgroundLoader->RemoveAllLocks();
        }

        char* oamManager = func_0203bd08();
        ResetOAMManager_0203bd24(oamManager);
        ResetSoundEffects_0205e8ec((SoundEffectManager_0205e8ec*)gSoundEffectManager_02108760);
        PlayMusic_0209c3b4((Struct_0209c3b4_2*)gMusicManager_02109bf4, 2);
        while (scene->state_0_ != -1) {
            UpdateInput_02012efc();
            if (++scene->frameCount_4_ >= 0xffffff) {
                scene->frameCount_4_ = 1;
            }
            ResetGeometryEngine_020c52e8();
            ResetMatrixStacks_020c5414();
            *(volatile unsigned short*)0x4000060 &= 0xcfdf;
            switch (scene->state_0_) {
            case 100:
                UpdateDebugMenu_ov020_0218c840(scene);
                break;
            default:
                scene->state_0_ = -1;
                break;
            }
            Swap3DBuffers_020d86d0(0, 1);
            CleanInvalidateOAMBuffers_0203bd88(oamManager);
            WaitForVBlank_020c9820();
            UploadOAMBuffers_0203bdb0((OAMManager_0203bdb0*)oamManager);
            func_020bbcb4();
            UpdateSound_020bbd9c();
            WriteBrightnessRegister_020c39a0((short*)0x400006c, 0);
            WriteBrightnessRegister_020c39a0((short*)0x400106c, 0);
        }

        if (GetGameMode_0200fb9c((char*)gameState) == 0) {
            SetTitleState_02012010(gameState, 6);
        } else if (GetGameMode_0200fb9c((char*)gameState) == 5) {
            SetTitleState_02012010(gameState, 6);
        }
    }

    DestroyBootScene_ov020_0218d8d8((Struct_ov020_0218b710_3*)scene);
    ((TextureArena*)((TextureVRAMArea_0203d028*)scene->textureArena_244_))->Reset();
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
}
