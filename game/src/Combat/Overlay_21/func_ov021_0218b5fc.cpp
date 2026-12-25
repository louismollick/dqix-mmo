#include <globaldefs.h>
#include "NitroSDK/Graphics.h"

static inline unsigned long inline_ov021_0218b5fc_2(volatile unsigned int* arg0) { return *arg0; }
static inline void inline_ov021_0218b5fc(volatile unsigned int* arg0, unsigned int arg1) { *arg0 = arg1; }

#if defined(jpn)
enum { Enum_ov021_0218b5fc_1288 = 0x608, Enum_ov021_0218b5fc_7720 = 0x1c4c, Enum_ov021_0218b5fc_307768 = 0x48e10, Enum_ov021_0218b5fc_3512 = 0xd90, Enum_ov021_0218b5fc_3464 = 0xd4c };
#else
enum { Enum_ov021_0218b5fc_1288 = 0x508, Enum_ov021_0218b5fc_7720 = 0x1e28, Enum_ov021_0218b5fc_307768 = 0x4b238, Enum_ov021_0218b5fc_3512 = 0xdb8, Enum_ov021_0218b5fc_3464 = 0xd88 };
#endif

#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/OverlayId.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_020ca458 func_020cbf24
#endif

#if defined(jpn)
#define func_020c555c func_020c7028
#endif

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_020c51dc func_020c6ca8
#endif


struct AllocatorUnion;
struct TextureVRAMArea_0203d028;
struct GameState_0200f3a4_9;
struct OAMManager_0203bdb0;
struct GameResources;
struct Struct_0209c3b4_2;
struct MusicManager_02109bf4_4;
struct Struct_02109bf4_3;

extern "C" void func_020a1df8(int arg0);
extern "C" void func_020a1e54(int arg0);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void SetResources_0200fb84(int* gameState, int resources);
extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);
extern "C" void* func_0203bd08(void);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" int* GetSpriteTextManager_0203bd14();
extern "C" int func_0203be4c(void* arg0);
extern "C" void LoadSpriteTextPalettes_0203c35c(int* spriteTextManager);
extern "C" void MapVRAMBanksToLCDC(unsigned short mask);
extern "C" void func_020ca458(unsigned int arg0, void* arg1, int arg2);
extern "C" int DisableLCDCMappedVRAMBanks(void);
extern "C" void func_020c51dc();
extern "C" void ResetMatrixStacksToIdentity_020c537c();
void LockStagedTextureVRAMCopying();
void UnlockStagedTextureVRAMCopying();
void UpdateVRAMStagingVRAMBanks();
extern "C" void MapVRAMBanksToTextureImage(int handle);
extern "C" void MapVRAMBanksToTexturePalette(int value);
extern "C" void MapVRAMBanksToMainBG(int v);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void MapVRAMBanksToMainObj(int mode);
extern "C" void MapVRAMBanksToSubObj(int value);
extern "C" void SetMainDisplayAndBGMode_020c391c(int displayMode, int bgMode, int isBG03D);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void func_020c555c(int arg0);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void InitMessageWindow_02042c68(void* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void func_020440a4(void* arg0);
extern "C" void InitMessageGlyphs_020432c4(void* window);
extern "C" void SetProtagonistObjectIndex_020100a0(GameState* gameState, int protagonistObjectIndex);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_ov009_0218454c(void* arg0, int arg1, int arg2);
extern "C" void* FindFreePartyMemberData_02010954(char* gameState);
extern "C" void func_ov009_021842a0(void* arg0, SafeAllocator* arg1);
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2* manager, int musicIndex);
extern "C" void WaitForVBlank_020c9820();
extern "C" void TurnOnMainDisplay_020c38d4();
extern "C" void ResetGameSpeedAndDeltaTime_02010124(GameState_0200f3a4_9* gameState);
extern "C" int GetGameMode_0200fb9c(char* gameState);
extern "C" void UpdateInput_02012efc();
extern "C" void DrawHeroCreationScene_ov021_0218bb30(void* scene);
extern "C" void func_020bbcb4();
extern "C" void func_ov009_02184ca4(void* arg0);
extern "C" void UploadOAMBuffers_0203bdb0(OAMManager_0203bdb0* oamManager);
void UpdateAndApplyBrightness(GameResources* resources);
extern "C" void DestroyCompanionCreation_ov009_02184848(void* menu);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" void StopStream_0203ad88(void* manager, void* handle, int fadeDuration);
extern "C" void PlayPendingSound_0203aa08(void* manager);
extern "C" void ResetMusic_0209c20c(Struct_02109bf4_3* manager);
extern "C" void DestroyMessageWindow_02043000(char* window);
extern char gMainHeap_02114e20;
extern char gMusicManager_02109bf4;
extern int data_02114e50;

struct Struct_ov021_0218bbc4 {
    unsigned short unknown_0_[8];
};

extern Struct_ov021_0218bbc4 data_ov021_0218bbc4;

struct Struct_ov021_0218b5fc {
    char unknown_0_[0x28];
    unsigned char allowBrightnessApply_28_;
    char unknown_29_[0x2c - 0x29];
    SafeAllocator allocator_2c_;
    void* pCreationMenu_40_;
    char textureArena_44_[0xb4 - 0x44];
    char* pMemberData_b4_;
    int isFinished_b8_;
};

struct Struct_ov021_0218b5fc_2;
extern "C" void UpdateHeroCreationScene_ov021_0218baf8(Struct_ov021_0218b5fc_2* scene);

// USA: RunHeroCreationScene_ov021_0218b5fc
extern "C" ARM void RunHeroCreationScene_ov021_0218b5fc(Struct_ov021_0218b5fc* scene) {
#if !defined(jpn)
    func_020a1df8(3);
#endif
    LoadOverlay_020a1940(OVERLAY_ID(9));
    LoadOverlay_020a1940(OVERLAY_ID(23));
    GameState* gameState = GameState::GetInstance();
    SetResources_0200fb84((int*)gameState, (int)scene);
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    BackgroundLoader::GetInstance()->MaybeReset();
    void* oamManager = func_0203bd08();
    ResetOAMManager_0203bd24((char*)oamManager);
    *(int*)oamManager = 0;
    int* spriteTextManager = GetSpriteTextManager_0203bd14();
    *spriteTextManager = func_0203be4c(oamManager) + 0x200;
    LoadSpriteTextPalettes_0203c35c(spriteTextManager);
    spriteTextManager[Enum_ov021_0218b5fc_1288 / 4] = 0x7000;
    MapVRAMBanksToLCDC(0x1ff);
    func_020ca458(0, (void*)0x6800000, 0xa4000);
    DisableLCDCMappedVRAMBanks();
    Nitro3D_FinishRender();
    func_020c51dc();
    ResetMatrixStacksToIdentity_020c537c();
    LockStagedTextureVRAMCopying();
    MapVRAMBanksToTextureImage(1);
    InitializeTextureImageAllocation(1, 1);
    MapVRAMBanksToTexturePalette(0x40);
    InitializeTexturePaletteVRAMAllocation((unsigned int)((void*)0x4000), 1);
    MapVRAMBanksToMainBG(0x10);
    MapVRAMBanksToSubBG(4);
    MapVRAMBanksToMainObj(0x20);
    unsigned int mainDisplayControl = inline_ov021_0218b5fc_2(&DISPCNT);
#if defined(jpn)
    mainDisplayControl = (mainDisplayControl & 0xffcfffef) | 0x10;
#else
    mainDisplayControl &= 0xffcfffef;
    mainDisplayControl |= 0x10;
#endif
    inline_ov021_0218b5fc(&DISPCNT, mainDisplayControl);
    MapVRAMBanksToSubObj(8);
    DISPCNTSUB = (DISPCNTSUB & 0xffcfffef) | 0x10;
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
    mainDisplayControl = inline_ov021_0218b5fc_2(&DISPCNT);
    mainDisplayControl = (mainDisplayControl & ~0x1f00) | 0x1f00;
    inline_ov021_0218b5fc(&DISPCNT, mainDisplayControl);
    SetMainDisplayAndBGMode_020c391c(1, 0, 1);

    BG1CNT = (BG1CNT & 0x43) | 0x1d00;
    BG2CNT = (BG2CNT & 0x43) | 0x1e08;
    BG3CNT = (BG3CNT & 0x43) | 0x1f0c;
    BG0CNT = (BG0CNT & ~3) | 2;
    BG1CNT = (BG1CNT & ~3) | 3;
    BG2CNT = (BG2CNT & ~3) | 1;
    BG3CNT = BG3CNT & ~3;
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
    SetSubBGMode_020c3984(0);

    BG0CNTSUB = (BG0CNTSUB & 0x43) | 0x1d00;
    BG1CNTSUB = (BG1CNTSUB & 0x43) | 0x1e10;
    BG2CNTSUB = (BG2CNTSUB & 0x43) | 0x1f18;
    BG0CNTSUB = (BG0CNTSUB & ~3) | 2;
    BG1CNTSUB = (BG1CNTSUB & ~3) | 1;
    BG2CNTSUB = BG2CNTSUB & ~3;
    BG3CNTSUB = (BG3CNTSUB & ~3) | 3;
    *(unsigned short*)0x4000304 |= 0x8000;
    Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);

    Struct_ov021_0218bbc4 edgeColors = data_ov021_0218bbc4;
    func_020c555c((int)&edgeColors);
    ((TextureArena*)(scene->textureArena_44_))->Initialize(0x4000, 0x40);
    void* messageWindow = GetMessageWindow_020421a0();
    InitMessageWindow_02042c68(messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    func_020440a4(messageWindow);
    *(char**)((char*)messageWindow + Enum_ov021_0218b5fc_7720) = scene->textureArena_44_;
    ((TextureArena*)((TextureVRAMArea_0203d028*)scene->textureArena_44_))->Reset();
    ((TextureArena*)(scene->textureArena_44_))->Restore();
    InitMessageGlyphs_020432c4(messageWindow);
    ((TextureArena*)(scene->textureArena_44_))->Save();
    SetProtagonistObjectIndex_020100a0(gameState, 0);
    scene->allocator_2c_.CreateTypeA(AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, Enum_ov021_0218b5fc_307768), Enum_ov021_0218b5fc_307768);
    scene->allocator_2c_.Reset();
    scene->pCreationMenu_40_ = scene->allocator_2c_.Allocate(Enum_ov021_0218b5fc_3512);
    func_ov009_0218454c(scene->pCreationMenu_40_, 0, 0);
    scene->pMemberData_b4_ = (char*)FindFreePartyMemberData_02010954((char*)gameState);
    *(short*)(scene->pMemberData_b4_ + 0x568) = GetProtagonistObjectIndex_020100a8(gameState);
    *(char**)((char*)scene->pCreationMenu_40_ + Enum_ov021_0218b5fc_3464) = scene->pMemberData_b4_;
    func_ov009_021842a0(scene->pCreationMenu_40_, &scene->allocator_2c_);
    PlayMusic_0209c3b4((Struct_0209c3b4_2*)&gMusicManager_02109bf4, 2);
    WaitForVBlank_020c9820();
    TurnOnMainDisplay_020c38d4();
    DISPCNTSUB |= 0x10000;
    ResetGameSpeedAndDeltaTime_02010124((GameState_0200f3a4_9*)gameState);

    for (;;) {
        if (GetGameMode_0200fb9c((char*)gameState) == 0 || scene->isFinished_b8_ != 0) {
            break;
        }
        UpdateInput_02012efc();
        UpdateHeroCreationScene_ov021_0218baf8((Struct_ov021_0218b5fc_2*)scene);
        DrawHeroCreationScene_ov021_0218bb30(scene);
        scene->allowBrightnessApply_28_ = 1;
        WaitForVBlank_020c9820();
        func_020bbcb4();
        func_ov009_02184ca4(scene->pCreationMenu_40_);
        UploadOAMBuffers_0203bdb0((OAMManager_0203bdb0*)func_0203bd08());
        UpdateAndApplyBrightness((GameResources*)scene);
        data_02114e50++;
        gameState->CalculateDeltaTime(0x411b);
    }

    DestroyCompanionCreation_ov009_02184848(scene->pCreationMenu_40_);
    StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
    StopStream_0203ad88(&gMusicManager_02109bf4, 0, 0);
    PlayPendingSound_0203aa08(&gMusicManager_02109bf4);
    ResetMusic_0209c20c((Struct_02109bf4_3*)&gMusicManager_02109bf4);
    DestroyMessageWindow_02043000((char*)messageWindow);
    ((TextureArena*)((TextureVRAMArea_0203d028*)scene->textureArena_44_))->Reset();
    SetResources_0200fb84((int*)gameState, 0);
#if !defined(jpn)
    func_020a1e54(1);
#endif
}
