#include <globaldefs.h>

#if defined(jpn)
#define REGION_VALUE(jpnValue, usaValue) jpnValue
extern "C" void func_02022da0(void*);
#else
#define REGION_VALUE(jpnValue, usaValue) usaValue
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/Script.h"
#include "Combat/CombatScriptContext.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Combat/MapDisplay.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Memory.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" void* func_0203bd08(void);
extern "C" void* GetBGVRAMManager_0203b628(void);
extern "C" void FadeOutSubScreen_02021428(void* subScreenDisplay, int duration);

extern "C" int func_020420e8(void* arg0, int arg1);

extern "C" void ResetBGVRAMManager_0203b66c(char* bgVRAMManager);
extern "C" void func_0203bd78(char* arg0);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" void FillBGScreenBuffer_0203b718(void* bgVRAMManager, int screen, int bg, int fillByte);
extern "C" void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager);
struct Sprite_02043368_2;

extern "C" int QueueMinimapScript_02020b98(void* subScreenDisplay);
extern "C" void ClearTreasureMarkers_02026644(char* subScreenDisplay);
#if defined(jpn)
extern "C" void func_020211b0(char* arg0, int arg1);
#else
extern "C" void func_020211b0(char* arg0, int* arg1);
#endif
#if defined(jpn)
#else
#endif
extern "C" int UploadMapNamePlate_02023330(void* subScreenDisplay, int isWaitingForVBlank);
extern "C" void DrawAllPartyMemberPanelTexts_02020aa0(void* subScreenDisplay);
#if defined(jpn)
extern "C" void LoadMinimapBackground_02020fc4(void* subScreenDisplay, int loadTaskId, SafeAllocator* allocator);
#else
extern "C" void LoadMinimapBackground_02020fc4(void* subScreenDisplay, int* loadTaskId, SafeAllocator* allocator);
#endif
extern "C" void func_020210f8(char* arg0, int* arg1, SafeAllocator* arg2);
extern "C" void func_0202445c(void* arg0);
extern "C" void RebuildPartyOrders_ov017_02191234(void* gameResources);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void DrawSubScreenDisplay_0202343c(void* display);
extern "C" void InvalidatePartyMapIcons_02026b7c(unsigned char* subScreenDisplay);
extern "C" void UpdatePartyMapIcons_02026bdc(void* subScreenDisplay, int isInvalidationCleared);

extern const char* data_020ef460[];
extern char data_020ef598;
extern char data_020ef5a5;
extern Script::OpcodeLookupEntry data_020ef4e8[];
extern char data_020ef5b9;

static inline SafeAllocator* inline_02021578(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// USA: LoadZoneMapDisplay_02021578
extern "C" ARM void LoadZoneMapDisplay_02021578(Struct_02020554* subScreenDisplay) {
    void* fileData;
    unsigned int length;
    char imageInnerFile[0x40];
    Script runner;

    BackgroundLoader* loader;
    GameResources* gameResources;
    int i;
    int imageIndex;
    int imageTaskIndex;
    Zone3D_StructPtr_8* zoneRecord;
    char* oamManager;
    char* bgVRAMManager;
    SafeAllocator* allocator;
    int step;

    GameState::GetInstance();
    loader = BackgroundLoader::GetInstance();
    zoneRecord = GetZone3D_02012fe4()->pUnknownStruct_8_;
    gameResources = GetGameResources();
    oamManager = (char*)func_0203bd08();
    bgVRAMManager = (char*)GetBGVRAMManager_0203b628();
    step = subScreenDisplay->step_9c2_;
    allocator = inline_02021578(gameResources, 12);

    if (step == 0) {
        subScreenDisplay->isMapLoadFailed_9c7_ = 0;
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
#if !defined(jpn)
        loader->AddFence();
        subScreenDisplay->mapNameLoadTaskId_9f8_ = loader->QueueLoadFileInGP2(
            data_020ef460[1],
            data_020ef460[0], (SafeAllocator*)0);
#endif
        loader->AddFence();
        subScreenDisplay->minimapScriptLoadTaskId_9d0_ = QueueMinimapScript_02020b98(subScreenDisplay);
        subScreenDisplay->shipMapPositionsLoadTaskId_a30_ = loader->QueueLoadFileInGP2(
            data_020ef460[REGION_VALUE(1, 2)],
            &data_020ef598, (SafeAllocator*)0);
        subScreenDisplay->minimapSpriteLoadTaskId_9cc_ = loader->QueueLoadFile(&data_020ef5a5, (SafeAllocator*)0);
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
#if !defined(jpn)
    } else if (step == 1) {
        if (loader->GetTaskStatus(subScreenDisplay->mapNameLoadTaskId_9f8_) == 0) return;
        VectorizedMemset(subScreenDisplay->mapName_ba2_, 0, 0x40);
        data_020fdc4c.pMapName_4_ = 0;
        subScreenDisplay->mapNameWidth_be4_ = 0;
        subScreenDisplay->mapNameScrollOffset_be8_ = 0;
        subScreenDisplay->mapNameScrollState_bec_ = 0;
        subScreenDisplay->mapNameScrollWaitCount_bee_ = 0;
        loader->GetLoadedFileByID(subScreenDisplay->mapNameLoadTaskId_9f8_, &fileData, &length);
        runner.Initialize();
        runner.SetOpcodeLookup(data_020ef4e8);
        runner.Load(fileData, length);
        runner.Execute();
        const char* mapName = data_020fdc4c.pMapName_4_;
        if (mapName != 0) {
            memcpy(subScreenDisplay->mapName_ba2_, mapName, strlen(mapName));
            subScreenDisplay->mapNameWidth_be4_ = func_020420e8(subScreenDisplay->mapName_ba2_, 0);
        }
        BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->mapNameLoadTaskId_9f8_);
        subScreenDisplay->mapNameLoadTaskId_9f8_ = -1;
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
#endif
    } else if (step == REGION_VALUE(1, 2)) {
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        if (IsBrightnessWithinValidRange((GameResources*)gameResources, true) != 0) return;
        ResetSubScreenDisplay_02020720(subScreenDisplay);
        func_02020838(subScreenDisplay);
        ResetBGVRAMManager_0203b66c(bgVRAMManager);
        allocator->Reset();
        func_0203bd78(oamManager);
        ResetOAMManager_0203bd24(oamManager);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, 0);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 1, 0);
        UploadBGScreenBuffers_0203ba74(bgVRAMManager);
        for (i = 0; i < 0x1c; i++) {
            ((OBJSpriteSet::Metatile*)(&subScreenDisplay->metatiles_e8_[i]))->Reset();
        }
        ((OBJSpriteSet*)((char*)&subScreenDisplay->spriteSet_94_))->Reset();
        subScreenDisplay->spriteSet_94_.isSubScreen_50_ = 1;
        subScreenDisplay->spriteSet_94_.pMetatiles_40_ = subScreenDisplay->metatiles_e8_;
        subScreenDisplay->spriteSet_94_.metatileCount_4c_ = 0x1c;
        int zoneType = zoneRecord->unknown_c_low_;
        if (zoneType == 0) {
            subScreenDisplay->scrollMode_14_ = 3;
        } else if (zoneType == 7) {
            subScreenDisplay->scrollMode_14_ = 1;
        } else {
            subScreenDisplay->scrollMode_14_ = 0;
        }
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
#if defined(jpn)
    }
    if (subScreenDisplay->step_9c2_ == 2) {
#else
    } else if (step == 3) {
#endif
        int minimapScriptStatus = loader->GetTaskStatus(subScreenDisplay->minimapScriptLoadTaskId_9d0_);
        if (minimapScriptStatus == 0) return;
        subScreenDisplay->imageCount_24_ = 0;
        subScreenDisplay->pieceCount_30_ = 0;
        if (minimapScriptStatus == -1) {
            subScreenDisplay->step_9c2_ = 0x64;
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->minimapScriptLoadTaskId_9d0_);
            subScreenDisplay->minimapScriptLoadTaskId_9d0_ = -1;
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->shipMapPositionsLoadTaskId_a30_);
            subScreenDisplay->shipMapPositionsLoadTaskId_a30_ = -1;
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->minimapSpriteLoadTaskId_9cc_);
            subScreenDisplay->minimapSpriteLoadTaskId_9cc_ = -1;
            subScreenDisplay->isMapLoadFailed_9c7_ = 1;
            return;
        }
#if defined(jpn)
        RunMinimapScript_02020c18(subScreenDisplay, subScreenDisplay->minimapScriptLoadTaskId_9d0_, allocator);
#else
        RunMinimapScript_02020c18(subScreenDisplay, &subScreenDisplay->minimapScriptLoadTaskId_9d0_, allocator);
#endif
        if (subScreenDisplay->hasLoadedTreasureMarkers_779_ != 0) {
            subScreenDisplay->isTreasureMarkerLoadPending_9b8_ = 1;
            subScreenDisplay->treasureMarkerLoadStep_9b9_ = 0;
            ClearTreasureMarkers_02026644((char*)subScreenDisplay);
        }
        loader->AddFence();
        sprintf(imageInnerFile, &data_020ef5b9, subScreenDisplay->backgroundImageName_548_);
        subScreenDisplay->backgroundImageLoadTaskId_9d4_ = loader->QueueLoadFileInGP2(
            data_020ef460[REGION_VALUE(1, 2)], imageInnerFile, (SafeAllocator*)0);
        for (imageIndex = 0; imageIndex < subScreenDisplay->imageCount_24_; imageIndex++) {
            sprintf(imageInnerFile, &data_020ef5b9,
                    (subScreenDisplay->pImages_20_)[imageIndex].pName_4_);
            subScreenDisplay->imageLoadTaskIds_9d8_[imageIndex] = loader->QueueLoadFileInGP2(
                data_020ef460[REGION_VALUE(1, 2)], imageInnerFile, (SafeAllocator*)0);
        }
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    }

    if (subScreenDisplay->step_9c2_ == REGION_VALUE(3, 4)) {
        if (loader->GetTaskStatus(subScreenDisplay->shipMapPositionsLoadTaskId_a30_) == 0) return;
#if defined(jpn)
        func_020211b0((char*)subScreenDisplay, subScreenDisplay->shipMapPositionsLoadTaskId_a30_);
#else
        func_020211b0((char*)subScreenDisplay, &subScreenDisplay->shipMapPositionsLoadTaskId_a30_);
#endif
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    }
    if (subScreenDisplay->step_9c2_ == REGION_VALUE(4, 5)) {
        if (loader->GetTaskStatus(subScreenDisplay->minimapSpriteLoadTaskId_9cc_) == 0) return;
#if defined(jpn)
        LoadMinimapSprites_02020aec(subScreenDisplay, subScreenDisplay->minimapSpriteLoadTaskId_9cc_, allocator);
#else
        LoadMinimapSprites_02020aec(subScreenDisplay, &subScreenDisplay->minimapSpriteLoadTaskId_9cc_, allocator);
#endif
#if defined(jpn)
        func_02022da0(subScreenDisplay);
#else
        char* subObjVRAM = (char*)0x6600000;
        memcpy(subScreenDisplay->mapNameBackgroundTile_bf0_, subObjVRAM + 0x2c20, 0x40);
        UploadMapNamePlate_02023330(subScreenDisplay, 1);
#endif
        DrawAllPartyMemberPanelTexts_02020aa0(subScreenDisplay);
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    }
    if (subScreenDisplay->step_9c2_ == REGION_VALUE(5, 6)) {
        if (loader->GetTaskStatus(subScreenDisplay->backgroundImageLoadTaskId_9d4_) == 0) return;
#if defined(jpn)
        LoadMinimapBackground_02020fc4((char*)subScreenDisplay, subScreenDisplay->backgroundImageLoadTaskId_9d4_, allocator);
#else
        LoadMinimapBackground_02020fc4((char*)subScreenDisplay, &subScreenDisplay->backgroundImageLoadTaskId_9d4_, allocator);
#endif
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    }
    if (subScreenDisplay->step_9c2_ == REGION_VALUE(6, 7)) {
        for (imageTaskIndex = 0; imageTaskIndex < subScreenDisplay->imageCount_24_; imageTaskIndex++) {
            if (loader->GetTaskStatus(subScreenDisplay->imageLoadTaskIds_9d8_[imageTaskIndex]) == 0) return;
        }
        func_020210f8((char*)subScreenDisplay, subScreenDisplay->imageLoadTaskIds_9d8_, allocator);
        func_0202445c(subScreenDisplay);
        RebuildPartyOrders_ov017_02191234(gameResources);
        subScreenDisplay->isRedrawPending_55c_ = 1;
        subScreenDisplay->isSubScreenFadeInPending_9c4_ = 1;
        subScreenDisplay->subScreenFadeInDelay_9c8_ = 0;
        subScreenDisplay->isLoading_9c3_ = 0;
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
        WaitForVBlank_020c9820();
        DrawSubScreenDisplay_0202343c(subScreenDisplay);
        func_0202445c(subScreenDisplay);
        InvalidatePartyMapIcons_02026b7c((unsigned char*)subScreenDisplay);
        UpdatePartyMapIcons_02026bdc(subScreenDisplay, 0);
    }
}
