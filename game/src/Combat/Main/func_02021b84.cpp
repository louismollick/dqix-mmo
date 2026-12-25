#include "NitroSDK/Memory.h"
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Combat/MapDisplay.h"
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"



extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0203bd08(void);
extern "C" void* GetBGVRAMManager_0203b628(void);
extern "C" void FadeOutSubScreen_02021428(void* subScreenDisplay, int duration);

extern "C" void SetUpSubScreenBackgrounds_020209d0(void* subScreenDisplay);
extern "C" void ResetBGVRAMManager_0203b66c(char* bgVRAMManager);
extern "C" void func_0203bd78(char* arg0);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" void FillBGScreenBuffer_0203b718(void* bgVRAMManager, int screen, int bg, int fillByte);
extern "C" void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void UploadTreasureMapBG_02020cb8(void* subScreenDisplay, int* taskId);
extern "C" void UploadTreasureMapImage_02020e58(void* subScreenDisplay, int* taskId);
extern "C" void SetSubScreenMapName_02026428(void* display, const char* mapName);
extern "C" void SetSubScreenMapLevel_02026470(void* display, int level);
struct Sprite_02043368_2;
struct PacEntry_02020aec;
extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" int func_020233b8(void* arg0, int arg1);
extern "C" void* func_0203be4c(void);
extern "C" void DrawAllPartyMemberPanelTexts_02020aa0(void* subScreenDisplay);
extern "C" void UpdatePartyMemberPanels_02026f34(void* display);
extern "C" void RebuildPartyOrders_ov017_02191234(void* gameResources);
extern "C" void DrawSubScreenDisplay_0202343c(void* display);
extern "C" void InvalidatePartyMapIcons_02026b7c(unsigned char* subScreenDisplay);
extern "C" void UpdatePartyMapIcons_02026bdc(void* subScreenDisplay, int isInvalidationCleared);
extern "C" int QueueMinimapScript_02020b98(void* subScreenDisplay);

extern char data_020ef5c0[];
extern char data_020ef5d8[];
extern int data_020ef460;
extern char data_020ef5df[];

static inline SafeAllocator* inline_02021b84(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// USA: LoadTreasureMapDisplay_02021b84
extern "C" ARM void LoadTreasureMapDisplay_02021b84(Struct_02020554* subScreenDisplay) {
    char imageInnerFile[0x18];
    void* fileData;
    unsigned int length;

    GameState* gameState;
    BackgroundLoader* loader;
    GameResources* gameResources;
    char* oamManager;
    char* bgVRAMManager;
    SafeAllocator* allocator;
    GrottoStruct* grotto;
    int step;

    gameState = GameState::GetInstance();
    loader = BackgroundLoader::GetInstance();
    GetZone3D_02012fe4();
    gameResources = GetGameResources();
    oamManager = (char*)func_0203bd08();
    bgVRAMManager = (char*)GetBGVRAMManager_0203b628();
    allocator = inline_02021b84(gameResources, 12);
    grotto = gameState->GetGrottoStruct();
    step = subScreenDisplay->step_9c2_;

    if (step == 0) {
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        loader->AddFence();
        subScreenDisplay->treasureMapBGLoadTaskId_9fc_ = loader->QueueLoadFile(
            data_020ef5c0,
            (SafeAllocator*)0);
        sprintf(imageInnerFile,
            data_020ef5d8,
            grotto->activeMapImageName);
        subScreenDisplay->treasureMapImageLoadTaskId_a00_ = loader->QueueLoadFileInGP2(

            *(const char**)((char*)&data_020ef460 + 0xc),
            imageInnerFile, (SafeAllocator*)0);
        strcpy((char*)subScreenDisplay->treasureMapImageName_a45_, grotto->activeMapImageName);
        subScreenDisplay->minimapScriptLoadTaskId_9d0_ = QueueMinimapScript_02020b98(subScreenDisplay);
        subScreenDisplay->treasureMapMinimapSpriteLoadTaskId_a04_ = loader->QueueLoadFile(
            data_020ef5df,
            (SafeAllocator*)0);
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 1) {
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        if (IsBrightnessWithinValidRange((GameResources*)gameResources, true) != 0) return;
        if (loader->GetTaskStatus(subScreenDisplay->treasureMapBGLoadTaskId_9fc_) == 0) return;
        if (loader->GetTaskStatus(subScreenDisplay->treasureMapImageLoadTaskId_a00_) == 0) return;
        ResetSubScreenDisplay_02020720(subScreenDisplay);
        SetUpSubScreenBackgrounds_020209d0(subScreenDisplay);
        allocator->Reset();
        ResetBGVRAMManager_0203b66c(bgVRAMManager);
        func_0203bd78(oamManager);
        ResetOAMManager_0203bd24(oamManager);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, 0);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 1, 0);
        UploadBGScreenBuffers_0203ba74(bgVRAMManager);
        WaitForVBlank_020c9820();
        UploadTreasureMapBG_02020cb8(subScreenDisplay, &subScreenDisplay->treasureMapBGLoadTaskId_9fc_);
        UploadTreasureMapImage_02020e58(subScreenDisplay, &subScreenDisplay->treasureMapImageLoadTaskId_a00_);
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 2) {
        int taskStatus = loader->GetTaskStatus(subScreenDisplay->minimapScriptLoadTaskId_9d0_);
        if (taskStatus == 0) return;
        if (taskStatus > 0) {
            RunMinimapScript_02020c18(subScreenDisplay,
                &subScreenDisplay->minimapScriptLoadTaskId_9d0_,
                allocator);
        } else {
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->minimapScriptLoadTaskId_9d0_);
            subScreenDisplay->minimapScriptLoadTaskId_9d0_ = -1;
        }
        subScreenDisplay->scrollMode_14_ = 1;
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 3) {
        if (loader->GetTaskStatus(subScreenDisplay->treasureMapMinimapSpriteLoadTaskId_a04_) == 0) return;
        subScreenDisplay->mapNameWidth_be4_ = 0;
        subScreenDisplay->mapNameScrollOffset_be8_ = 0;
        subScreenDisplay->mapNameScrollState_bec_ = 0;
        subScreenDisplay->mapNameScrollWaitCount_bee_ = 0;
        SetSubScreenMapName_02026428(subScreenDisplay, grotto->activeMapNameNoLevel);
        SetSubScreenMapLevel_02026470(subScreenDisplay, grotto->activeMapLevel);
        strcpy((char*)subScreenDisplay->treasureMapName_a55_, grotto->activeMapNameNoLevel);
        subScreenDisplay->treasureMapLevel_a95_ = grotto->activeMapLevel;
        fileData = 0;
        length = 0;
        loader->GetLoadedFileByID(subScreenDisplay->treasureMapMinimapSpriteLoadTaskId_a04_, &fileData, &length);
        for (int i = 0; i < 0x1c; i++) {
            ((OBJSpriteSet::Metatile*)(&subScreenDisplay->metatiles_e8_[i]))->Reset();
        }
        ((OBJSpriteSet*)((char*)&subScreenDisplay->spriteSet_94_))->Reset();
        subScreenDisplay->spriteSet_94_.isSubScreen_50_ = 1;
        subScreenDisplay->spriteSet_94_.pMetatiles_40_ = subScreenDisplay->metatiles_e8_;
        subScreenDisplay->spriteSet_94_.metatileCount_4c_ = 0x18;
        ((OBJSpriteSet*)((char*)&subScreenDisplay->spriteSet_94_))->LoadFromPAC((void*)((struct PacEntry_02020aec*)fileData), length, (SafeAllocator*)(allocator));
        ((OBJSpriteSet*)((int)((char*)&subScreenDisplay->spriteSet_94_)))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[9]), 1, 1);
        ((OBJSpriteSet*)((int)((char*)&subScreenDisplay->spriteSet_94_)))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[11]), 1, 1);
        *(int*)((char*)GetSpriteTextManager_0203bd14() +
                0x508
        ) = 0x2000;
        char* subOBJVRAM = (char*)0x06600000;
        VectorizedInvertedMemcpy(subOBJVRAM + 0x2c00, subScreenDisplay->mapNameBackgroundTile_bf0_, 0x40);
        func_020233b8(subScreenDisplay, 1);
        func_0203bd08();
        char* subOAMEntries = (char*)func_0203be4c() + 0x2e8;
        *(char**)GetSpriteTextManager_0203bd14() = subOAMEntries;
        BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->treasureMapMinimapSpriteLoadTaskId_a04_);
        subScreenDisplay->treasureMapMinimapSpriteLoadTaskId_a04_ = -1;
        DrawAllPartyMemberPanelTexts_02020aa0(subScreenDisplay);
        UpdatePartyMemberPanels_02026f34(subScreenDisplay);
        RebuildPartyOrders_ov017_02191234(gameResources);
        subScreenDisplay->isSubScreenFadeInPending_9c4_ = 1;
        subScreenDisplay->subScreenFadeInDelay_9c8_ = 0;
        subScreenDisplay->isLoading_9c3_ = 0;
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
        WaitForVBlank_020c9820();
        DrawSubScreenDisplay_0202343c(subScreenDisplay);
        InvalidatePartyMapIcons_02026b7c((unsigned char*)subScreenDisplay);
        UpdatePartyMapIcons_02026bdc(subScreenDisplay, 0);
    }
}
