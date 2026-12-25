#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/FontBankLoader.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/VRAM.h"
#include "Input/Input.h"
#include "Filesystem/FileIO.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_020c51dc func_020c6ca8
#endif



struct Struct_ov015_0218b810;
struct Struct_ov015_02192600_3;
struct Struct_0204a120_2;
struct TextureVRAMArea_0203d028;
struct GameState_0200f3a4_9;
struct OAMManager_0203bdb0;

struct Struct_ov015_021934f8 {
    char unknown_0_[0x2c8];
};

struct Struct_ov015_021934f8_2 {
#if defined(jpn)
    char unknown_0_[0x1788];
#else
    char unknown_0_[0x195a];
#endif
    unsigned char fontSize_195a_;
};

struct Struct_ov015_021934f8_3 {
    char unknown_0_[0x3c];
    int menuTables_3c_[4];
    int itemTable_4c_[6];
    char monsterTable_64_[0x70 - 0x64];
    char monsterBattleDataTable_70_[0x84 - 0x70];
    void* pScreenBitmap_84_;
    SafeAllocator itemTableAllocator_88_;
    SafeAllocator monsterTableAllocator_9c_;
    SafeAllocator monsterBattleDataTableAllocator_b0_;
    char unknown_c4_[0x124 - 0xc4];
    char textureArena_124_[0x194 - 0x124];
    int menuMode_194_;
    int otherMenuMode_198_;
    char unknown_19c_[0x1a4 - 0x19c];
    int menuPage_1a4_;
    char unknown_1a8_[0x22c - 0x1a8];
    unsigned long long msSinceFPSUpdate_230_;
    unsigned long long passEndMicroseconds_238_;
    unsigned long long updateEndMicroseconds_240_;
    unsigned long long averageFrameMicroseconds_248_;
    float fps_250_;
    char unknown_254_[0x268 - 0x250];
    char pageCursorRows_26c_[0x52];
};

extern "C" void SetResources_0200fb84(int*, int);
extern "C" void WriteBrightnessRegister_020c39a0(short*, int);
extern "C" void* func_0203bd08();
extern "C" void ResetOAMManager_0203bd24(char*);
void LockStagedTextureVRAMCopying();
extern "C" void func_020ca458(unsigned int, unsigned int, unsigned int);
extern "C" void SetMainDisplayAndBGMode_020c391c(int, int, int);
extern "C" void SetSubBGMode_020c3984(unsigned int);
void UpdateVRAMStagingVRAMBanks();
void UnlockStagedTextureVRAMCopying();
extern "C" void func_020c51dc();
extern "C" void ResetMatrixStacksToIdentity_020c537c();
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void func_02028ddc(void*);
extern "C" void SetPrintMode_02028d68(int);
extern "C" void func_02028dec(int);
extern "C" void func_ov015_02192600(struct Struct_ov015_02192600_3*);
extern "C" void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);
extern "C" void func_ov015_0218b810(struct Struct_ov015_0218b810*);
extern "C" void func_ov015_0218ba44(void*, int);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void func_020de848(void*);
extern "C" void LoadItemTableByCategories_020dea64(void*, SafeAllocator*, void*, unsigned int, const void*, int);
extern "C" void ClearMonsterTable_0206efc4(void*);
extern "C" void func_0206efd8(void*, void*);
extern "C" void ClearMonsterBattleDataTable_020709d8(void*);
extern "C" void func_020709ec(void*, void*);
extern "C" void InitCamera_0202df68(void*);
extern "C" void InitKeyControlledCamera_020a2cf0(struct Struct_0204a120_2*);
extern "C" void InitFollowCamera_020a2010(void*);
extern "C" void DisableCameraFollow_020a27a0(void*);
extern "C" void SetCamera_020100c4(GameState*, int);
extern "C" void ResetCharaViewerCamera_ov015_02192544(void*);
extern "C" void LoadSoundEffectSet_0205ea20(void*, int);
extern "C" void WaitForVBlank_020c9820();
extern "C" void TurnOnMainDisplay_020c38d4();
extern "C" void ResetGameSpeedAndDeltaTime_02010124(GameState_0200f3a4_9*);
extern "C" void SetGraphicsDMAChannel_020c3a0c(int);
unsigned long long GetCurrentTimestamp();
extern "C" void* GetMessageWindow_020421a0();
extern "C" void SetMessageWindowTextureArena_02042b30(void*, void*);
extern "C" void InitMessageGlyphs_020432c4(void*);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, const void*, int);
#else
extern "C" void StartMessage_0204500c(void*, const void*, int, int);
#endif
extern "C" void DrawMessageGlyphs_0204359c(void*, int);
extern "C" void UpdateMessageWindowGraphics_020439b0(void*, int);
extern "C" void BuildViewerMenu_ov015_02192700(void*);
extern "C" void func_02012de4(AllocatorUnion*);
extern "C" void UpdateInput_02012efc();
extern "C" void func_020bc028(int);
extern "C" void func_ov015_02190e88(void*);
extern "C" void func_ov015_02191294(void*);
extern "C" void func_ov015_02191668(void*);
extern "C" void func_ov015_02190d7c(void*);
extern "C" void DrawCharaViewer_ov015_021901c8(void*);
extern "C" void CleanInvalidateOAMBuffers_0203bd88(void* arg0);
extern "C" void PlayPendingSound_0203aa08(void*);
extern "C" void UpdateSound_020bbd9c();
extern "C" unsigned long long _ll_udiv(unsigned long long, unsigned long long);
extern "C" float func_0200c76c(unsigned long long);
extern "C" int ReadBrightnessRegister_020c39c8(unsigned short volatile*);
extern "C" void UploadOAMBuffers_0203bdb0(OAMManager_0203bdb0*);
extern "C" void func_020290ac(int);

extern AllocatorUnion gMainHeap_02114e20;
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern int data_ov015_02193cdc[];
extern char gSoundEffectManager_02108760;
extern int data_ov015_02194528[];
#if defined(jpn)
extern int data_ov015_0219480c[];
extern const char data_ov015_0219511b[];
extern "C" int func_020e052c(void*, void*, const char*, void*, short, unsigned char);
#endif

#define POWCNT1 (*(volatile unsigned short*)0x04000304)
#define MASTER_BRIGHT ((short*)0x0400006c)
#define MASTER_BRIGHT_SUB ((short*)0x0400106c)
#define BG0HOFS_SUB (*(volatile int*)0x04001010)

// USA: RunCharaViewer_ov015_021934f8
extern "C" ARM void RunCharaViewer_ov015_021934f8(Struct_ov015_021934f8_3* scene)
{
    GameState* gameState = GameState::GetInstance();
    if (gameState == NULL)
        return;
    SetResources_0200fb84((int*)gameState, (int)scene);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    backgroundLoader->MaybeReset();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    ClearLoadedFontSetForSize_02094b3c(fontLoader, 10);
    ClearLoadedFontSetForSize_02094b3c(fontLoader, 12);
    RequestFontLoad_02094b34(fontLoader, 0x69, 0, 0, 0);
    ClearLoadedFontSet_02094b38(fontLoader, 0x69);
    ClearLoadedFontSet_02094b38(fontLoader, 0);
    while (!UpdateFontLoad_02094b4c(fontLoader))
        backgroundLoader->RemoveAllLocks();

    WriteBrightnessRegister_020c39a0(MASTER_BRIGHT, -16);
    WriteBrightnessRegister_020c39a0(MASTER_BRIGHT_SUB, -16);
    char* oamManager = (char*)func_0203bd08();
    ResetOAMManager_0203bd24(oamManager);
    LockStagedTextureVRAMCopying();
    MapVRAMBanksToLCDC(0x1ff);
    func_020ca458(0, 0x6800000, 0xa4000);
    DisableLCDCMappedVRAMBanks();
    ReleaseTextureImageVRAMBanks();
    MapVRAMBanksToTextureImage(0xb);
    ReleaseTexturePaletteVRAMBanks();
    MapVRAMBanksToTexturePalette(0x60);
    DISPCNT = DISPCNT & ~DISPCNT_MASK_CHARACTER_BASE_64K;
    DISPCNT = DISPCNT & ~DISPCNT_MASK_SCREEN_BASE_64K;
    DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
    SetMainDisplayAndBGMode_020c391c(1, 0, 1);
    SetSubBGMode_020c3984(0);
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1100;
    ReleaseSubBGVRAMBanks();
    MapVRAMBanksToSubBG(4);
    ReleaseSubObjVRAMBanks();
    MapVRAMBanksToSubObj(0x100);
    DISPCNTSUB = (DISPCNTSUB & 0xffcfffef) | 0x10;
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
    WriteBrightnessRegister_020c39a0(MASTER_BRIGHT, 0);
    WriteBrightnessRegister_020c39a0(MASTER_BRIGHT_SUB, 0);
    POWCNT1 &= ~0x8000;
    Nitro3D_FinishRender();
    func_020c51dc();
    ResetMatrixStacksToIdentity_020c537c();
    BG1CNT = BG1CNT & ~3;
    BG0CNT = (BG0CNT & ~3) | 1;
    BG0CNTSUB = BG0CNTSUB & ~3;
    BG0HOFS_SUB = 0;
    scene->pScreenBitmap_84_ = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x6000);
    func_02028ddc(scene->pScreenBitmap_84_);
    SetPrintMode_02028d68(4);
    func_02028dec(1);
    InitializeTextureImageAllocation(3, 1);
    InitializeTexturePaletteVRAMAllocation((unsigned int)((void*)0x8000), 1);
    func_ov015_02192600((struct Struct_ov015_02192600_3*)scene);
    Set3DClearColorAndDepth_020c5588(0x594a, 0x10, 0x7fff, 0, 0);
    func_ov015_0218b810((struct Struct_ov015_0218b810*)&scene->menuTables_3c_);
    func_ov015_0218ba44(&scene->menuTables_3c_, 0);
    memset(scene->pageCursorRows_26c_, 0, 0x52);

    scene->itemTableAllocator_88_.ResetAllocatorPointer();
#if defined(jpn)
    scene->itemTableAllocator_88_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x16c00), 0x16c00);
#else
    scene->itemTableAllocator_88_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x17600), 0x17600);
#endif
    scene->itemTableAllocator_88_.Reset();
    func_020de848(scene->itemTable_4c_);
#if defined(jpn)
    func_020e052c(scene->itemTable_4c_, &scene->itemTableAllocator_88_, gItemDataPath_020f2a38, data_ov015_0219480c, 9, 1);
#else
    BackgroundLoader::AddLockGlobal();
    unsigned int fileSize;
    void* fileData;
    fileSize = 0;
    fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
    if (fileData != NULL)
        LoadItemTableByCategories_020dea64(scene->itemTable_4c_, &scene->itemTableAllocator_88_, fileData, fileSize, data_ov015_02193cdc, 9);
    BackgroundLoader::RemoveLockGlobal();
#endif

    scene->monsterTableAllocator_9c_.ResetAllocatorPointer();
    scene->monsterTableAllocator_9c_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x20000), 0x20000);
    scene->monsterTableAllocator_9c_.Reset();
    ClearMonsterTable_0206efc4(scene->monsterTable_64_);
    func_0206efd8(scene->monsterTable_64_, &scene->monsterTableAllocator_9c_);

    scene->monsterBattleDataTableAllocator_b0_.ResetAllocatorPointer();
    scene->monsterBattleDataTableAllocator_b0_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x20000), 0x20000);
    scene->monsterBattleDataTableAllocator_b0_.Reset();
    ClearMonsterBattleDataTable_020709d8(scene->monsterBattleDataTable_70_);
    func_020709ec(scene->monsterBattleDataTable_70_, &scene->monsterBattleDataTableAllocator_b0_);

    Struct_ov015_021934f8 camera;
    InitCamera_0202df68(&camera);
    InitKeyControlledCamera_020a2cf0((struct Struct_0204a120_2*)&camera);
    InitFollowCamera_020a2010(&camera);
    DisableCameraFollow_020a27a0(&camera);
    SetCamera_020100c4(gameState, (int)&camera);
    ResetCharaViewerCamera_ov015_02192544(scene);
    LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 0x65);
    WaitForVBlank_020c9820();
    TurnOnMainDisplay_020c38d4();
    DISPCNTSUB |= 0x10000;
    ResetGameSpeedAndDeltaTime_02010124((GameState_0200f3a4_9*)gameState);
    SetGraphicsDMAChannel_020c3a0c(0);
    GetCurrentTimestamp();
    Struct_ov015_021934f8_2* messageWindow = (Struct_ov015_021934f8_2*)GetMessageWindow_020421a0();
    SetMessageWindowTextureArena_02042b30(messageWindow, scene->textureArena_124_);
    ((TextureArena*)((struct TextureVRAMArea_0203d028*)scene->textureArena_124_))->Reset();
    ((TextureArena*)(scene->textureArena_124_))->Restore();
    InitMessageGlyphs_020432c4(messageWindow);
    ((TextureArena*)(scene->textureArena_124_))->Save();
#if defined(jpn)
    StartMessage_0204500c(messageWindow, data_ov015_0219511b, 0);
#else
    StartMessage_0204500c(messageWindow, data_ov015_02194528, 0, 0xe3);
#endif
    messageWindow->fontSize_195a_ = 8;
    for (unsigned int i = 0; i < 0x10; i++)
    {
        DrawMessageGlyphs_0204359c(messageWindow, 0x10);
        UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
    }
    scene->menuMode_194_ = 0;
    scene->otherMenuMode_198_ = 2;
    scene->menuPage_1a4_ = 0;
    BuildViewerMenu_ov015_02192700(scene);
    func_02012de4(&gMainHeap_02114e20);
    unsigned long long previousTimestamp = GetCurrentTimestamp();

    for (;;)
    {
        UpdateInput_02012efc();
        int isExiting;
        if (g_keyManager.TestKeysHeld(4) && g_keyManager.TestKeysHeld(8))
            isExiting = 1;
        else if (scene->menuPage_1a4_ == 0 && g_keyManager.TestKeysPressed(2))
            isExiting = 1;
        else
            isExiting = 0;
        if (isExiting)
        {
            func_020bc028(0);
            break;
        }
        if (g_keyManager.TestKeysPressed(8))
            ResetCharaViewerCamera_ov015_02192544(scene);
        switch (scene->menuMode_194_)
        {
        case 0:
            func_ov015_02190e88(scene);
            break;
        case 1:
            func_ov015_02191294(scene);
            break;
        case 2:
            func_ov015_02191668(scene);
            break;
        }
        func_ov015_02190d7c(scene);
        DrawCharaViewer_ov015_021901c8(scene);
        CleanInvalidateOAMBuffers_0203bd88(oamManager);
        PlayPendingSound_0203aa08(&gSoundEffectManager_02108760);
        UpdateSound_020bbd9c();

        unsigned long long previousUpdateEndMicroseconds = scene->updateEndMicroseconds_240_;
        scene->updateEndMicroseconds_240_ = _ll_udiv(GetCurrentTimestamp() * 64000, 33514);
        if (scene->passEndMicroseconds_238_ < scene->updateEndMicroseconds_240_)
        {
            unsigned long long frameMicroseconds = scene->updateEndMicroseconds_240_ - scene->passEndMicroseconds_238_;
            scene->averageFrameMicroseconds_248_ = (frameMicroseconds + scene->averageFrameMicroseconds_248_) >> 1;
        }
        if (previousUpdateEndMicroseconds < scene->updateEndMicroseconds_240_)
        {
            scene->msSinceFPSUpdate_230_ += _ll_udiv(scene->updateEndMicroseconds_240_ - previousUpdateEndMicroseconds, 1000);
            if (scene->msSinceFPSUpdate_230_ > 1000)
            {
                scene->msSinceFPSUpdate_230_ = 0;
                scene->fps_250_ = 1000000.0f / func_0200c76c(scene->averageFrameMicroseconds_248_);
            }
        }
        backgroundLoader->RemoveAllLocks();
        scene->passEndMicroseconds_238_ = _ll_udiv(GetCurrentTimestamp() * 64000, 33514);
        if (ReadBrightnessRegister_020c39c8((unsigned short volatile*)MASTER_BRIGHT) > -16)
            WaitForVBlank_020c9820();
        GetCurrentTimestamp();
        UploadOAMBuffers_0203bdb0((OAMManager_0203bdb0*)oamManager);
        func_020290ac(1);
        gameState->CalculateDeltaTime(_ll_udiv((GetCurrentTimestamp() - previousTimestamp) * 64000, 33514));
        previousTimestamp = GetCurrentTimestamp();
    }

    ClearLoadedFontSet_02094b38(fontLoader, 0x69);
    CancelFontLoad_02094ab0(fontLoader);
    LoadSoundEffectSet_0205ea20(&gSoundEffectManager_02108760, 0x64);
    InitFollowCamera_020a2010(&camera);
    InitKeyControlledCamera_020a2cf0((struct Struct_0204a120_2*)&camera);
    InitCamera_0202df68(&camera);
}
