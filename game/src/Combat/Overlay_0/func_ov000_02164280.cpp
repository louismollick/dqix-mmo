#include <globaldefs.h>
#include "Graphics/VRAMStaging.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

struct TextureImageVRAMState_0207df50 {
    unsigned int unknown_0_[10];
};

struct TexturePaletteVRAMState_0207df50_2 {
    unsigned int unknown_0_[2];
};

struct TextureVRAMArea_0203d028 {
    struct TextureImageVRAMState_0207df50 unknown_0_;
    struct TextureImageVRAMState_0207df50 savedImageState_28_;
    unsigned int imageAllocation_50_;
    unsigned int imageSize_54_;
    struct TexturePaletteVRAMState_0207df50_2 basePaletteState_58_;
    struct TexturePaletteVRAMState_0207df50_2 savedPaletteState_60_;
    unsigned int paletteAllocation_68_;
    unsigned int paletteSize_6c_;
};

struct Struct_ov000_02161e30_6 {
#if defined(jpn)
    char unknown_0_[0x27c];
#else
    char unknown1_0_[0x2cc];
#endif
    struct TextureVRAMArea_0203d028 textureArenas_2cc_[28];
};

struct Struct_ov000_02164280 {
#if defined(jpn)
    char unknown_0_[0x138];
#else
    char unknown1_0_[0x14c];
#endif
    struct TextureVRAMArea_0203d028 textureArena_14c_;
#if defined(jpn)
    char unknown_1a8_[0x36ac - 0x1a8];
#else
    char unknown_1bc_[0x36f0 - 0x1bc];
#endif
    char zoneTextureArena_36f0_[0x800];
};

extern "C" char* func_0203bd08(void);
extern "C" int* GetSpriteTextManager_0203bd14();
extern "C" void MapVRAMBanksToTextureImage(int handle);
extern "C" void MapVRAMBanksToSubObj(int value);
extern "C" void MapVRAMBanksToSubBG(int value);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" void LoadSpriteTextPalettes_0203c35c(int* spriteTextManager);
extern "C" void func_ov017_02195540(unsigned char* arg0);

// USA: SetUpBattleVRAM_ov000_02164280
extern "C" ARM void SetUpBattleVRAM_ov000_02164280(Struct_ov000_02164280* battleScene) {
    Struct_ov000_02161e30_6* gameResources = (Struct_ov000_02161e30_6*)GetGameResources();
    char* oamManager = func_0203bd08();
    int* spriteTextManager = GetSpriteTextManager_0203bd14();
    LockStagedTextureVRAMCopying();
    MapVRAMBanksToTextureImage(7);
    InitializeTextureImageAllocation(3, 1);
    MapVRAMBanksToSubObj(8);
    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & 0xffcfffef) | 0x10 | 0x200000;
    MapVRAMBanksToSubBG(0x180);

    battleScene->textureArena_14c_.unknown_0_ = gameResources->textureArenas_2cc_[27].unknown_0_;
    battleScene->textureArena_14c_.savedImageState_28_ = gameResources->textureArenas_2cc_[27].savedImageState_28_;
    battleScene->textureArena_14c_.imageAllocation_50_ = gameResources->textureArenas_2cc_[27].imageAllocation_50_;
    battleScene->textureArena_14c_.imageSize_54_ = gameResources->textureArenas_2cc_[27].imageSize_54_;
    battleScene->textureArena_14c_.basePaletteState_58_ = gameResources->textureArenas_2cc_[27].basePaletteState_58_;
    battleScene->textureArena_14c_.savedPaletteState_60_ = gameResources->textureArenas_2cc_[27].savedPaletteState_60_;
    battleScene->textureArena_14c_.paletteAllocation_68_ = gameResources->textureArenas_2cc_[27].paletteAllocation_68_;
    battleScene->textureArena_14c_.paletteSize_6c_ = gameResources->textureArenas_2cc_[27].paletteSize_6c_;
    ((TextureArena*)(&battleScene->textureArena_14c_))->Reset();

    ResetOAMManager_0203bd24(oamManager);
    LoadSpriteTextPalettes_0203c35c(spriteTextManager);
    func_ov017_02195540((unsigned char*)gameResources);
    ((TextureArena*)(gameResources->textureArenas_2cc_))->Reset();
    ((TextureArena*)((char*)gameResources->textureArenas_2cc_))->Restore();
    ((TextureArena*)(battleScene->zoneTextureArena_36f0_))->Initialize(0x18000, 0x800);
    ((TextureArena*)((char*)gameResources->textureArenas_2cc_))->Save();
    UpdateVRAMStagingVRAMBanks();
    UnlockStagedTextureVRAMCopying();
}
