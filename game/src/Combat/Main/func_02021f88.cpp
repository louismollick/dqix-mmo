#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Combat/MapDisplay.h"
#include "Resource/GameResources.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Resource/Brightness.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void* func_0203bd08(void);
extern "C" void* GetBGVRAMManager_0203b628(void);
extern "C" void FadeOutSubScreen_02021428(void* subScreenDisplay, int duration);

extern "C" void ResetBGVRAMManager_0203b66c(char* bgVRAMManager);
extern "C" void func_0203bd78(char* arg0);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" void FillBGScreenBuffer_0203b718(void* bgVRAMManager, int screen, int bg, int fillByte);
extern "C" void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager);
struct Sprite_02043368_2;

extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" void* func_0203be4c(void);
struct PacEntry_02020aec;
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void VectorizedInvertedMemcpy(void* arg0, void* arg1, int arg2);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void DrawAllPartyMemberPanelTexts_02020aa0(void* subScreenDisplay);
extern "C" void func_02027974(void* arg0, int arg1, void* arg2);
#if defined(jpn)
extern "C" void LoadMinimapBackground_02020fc4(void* subScreenDisplay, int loadTaskId, SafeAllocator* allocator);
#else
extern "C" void LoadMinimapBackground_02020fc4(void* subScreenDisplay, int* loadTaskId, SafeAllocator* allocator);
#endif
extern "C" void func_020210f8(char* arg0, int* arg1, SafeAllocator* arg2);
struct BGLayer_02020cb8;
extern "C" void func_0202445c(void* arg0);
extern "C" void RebuildPartyOrders_ov017_02191234(void* gameResources);
extern "C" void DrawSubScreenDisplay_0202343c(void* display);
extern "C" void InvalidatePartyMapIcons_02026b7c(unsigned char* subScreenDisplay);
extern "C" void UpdatePartyMapIcons_02026bdc(void* subScreenDisplay, int isInvalidationCleared);
extern "C" int QueueMinimapScript_02020b98(void* subScreenDisplay);
extern "C" int func_0201b5d8(int arg0);
extern "C" int func_0201b5b0(int arg0);
extern "C" void SetMinimapName_02023b0c(char* subScreenDisplay, char* minimapName);

extern "C" void __clear(void* arg0, unsigned int arg1);
extern int data_020ef460;
extern char data_020ef5fa[];
extern char data_020ef613[];
extern char data_020ef622[];
extern char data_020ef632[];
extern char data_020ef642[];
extern char data_020ef649[];
extern char data_020ef5b9[];
extern char data_020ef654[];
extern char data_020ef65d[];
extern char data_020ef668[];
extern char data_020ef671[];

struct Struct_02021f88_2 {
    char unknown_0_[0x10];
    unsigned int tileDataSize_10_;
    void* pTileData_14_;
};

struct Struct_02021f88 {
    unsigned char hasMapPosition_0_;
    unsigned char groupNumber_1_;
    unsigned char zoneCount_2_;
    unsigned char unknown_3_;
    short* pZoneIds_4_;
    int mapX_8_;
    int mapZ_c_;
    struct Struct_02021f88* pNext_10_;
};

static inline SafeAllocator* inline_02021f88(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

#if defined(jpn)
enum { Enum_02021f88_172 = 0xac, Enum_02021f88_0_2 = 4, Enum_02021f88_1004 = 0xc,
       Enum_02021f88_8192 = 0x2400, Enum_02021f88_9146 = 0x23da, Enum_02021f88_1288 = 0x608,
       Enum_02021f88_96 = 0x2c, Enum_02021f88_32 = 0x40 };
#else
enum { Enum_02021f88_0 = 0, Enum_02021f88_0_2 = 0, Enum_02021f88_1004 = 0x3ec,
       Enum_02021f88_8192 = 0x2000, Enum_02021f88_9146 = 0x23ba, Enum_02021f88_1288 = 0x508,
       Enum_02021f88_96 = 0x60, Enum_02021f88_32 = 0x20 };
#endif

static inline char* inline_02021f88_2(void* arg0) {
    return (char*)arg0 + Enum_02021f88_1004;
}

static inline char* inline_02021f88_3(char* arg0) {
    return arg0 + Enum_02021f88_8192;
}

// USA: LoadGrottoMapDisplay_02021f88
extern "C" ARM void LoadGrottoMapDisplay_02021f88(Struct_02020554* subScreenDisplay) {
    char floorLabelFilename[Enum_02021f88_32];
    char minimapName[0x10];
    char imageInnerFile[0x40];
    char environInnerFile[0x40];
    void* fileData;
    unsigned int length;
    Struct_02021f88_2* character;
    void* characterFileData;
    void* paletteFileData;
    unsigned int characterFileSize;
    unsigned int paletteFileSize;

    BackgroundLoader* loader;
    unsigned short* zone;
    GameResources* gameResources;
    char* oamManager;
    char* bgVRAMManager;
    int step;
    SafeAllocator* allocator;

    GameState::GetInstance();
    loader = BackgroundLoader::GetInstance();
    zone = GetZone3D_02012fe4();
    gameResources = GetGameResources();
    oamManager = (char*)func_0203bd08();
    bgVRAMManager = (char*)GetBGVRAMManager_0203b628();
    step = subScreenDisplay->step_9c2_;
    allocator = inline_02021f88(gameResources, 12);

    if (step == 0) {
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        loader->AddFence();
        subScreenDisplay->grottoMapSpriteLoadTaskId_a10_ = loader->QueueLoadFile(data_020ef5fa, (SafeAllocator*)0);
        int currentGrottoFloor = *(signed char*)((char*)zone + Enum_02021f88_9146);
#if !defined(jpn)
        __clear(floorLabelFilename, 0x20);
#endif
        if (func_0201b5d8(*zone)) {
            strcpy(floorLabelFilename, data_020ef613);
        } else {
            sprintf(floorLabelFilename, data_020ef622, currentGrottoFloor);
        }
#if defined(jpn)
        subScreenDisplay->floorLabelLoadTaskId_a14_ = loader->QueueLoadFile(floorLabelFilename, (SafeAllocator*)0);
#else
        subScreenDisplay->floorLabelLoadTaskId_a14_ = loader->QueueLoadFileInGP2(data_020ef632, floorLabelFilename, (SafeAllocator*)0);
#endif
        if (func_0201b5d8(*zone)) {
            subScreenDisplay->minimapScriptLoadTaskId_9d0_ = QueueMinimapScript_02020b98(subScreenDisplay);
        } else if (func_0201b5b0(*zone)) {
#if !defined(jpn)
            __clear(minimapName, 0x10);
#endif
            sprintf(minimapName, data_020ef642, *zone);
            SetMinimapName_02023b0c((char*)subScreenDisplay, minimapName);
        }
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 1) {
        if (loader->GetTaskStatus(subScreenDisplay->grottoMapSpriteLoadTaskId_a10_) == 0) return;
        if (loader->GetTaskStatus(subScreenDisplay->floorLabelLoadTaskId_a14_) == 0) return;
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        if (IsBrightnessWithinValidRange((GameResources*)gameResources, true) != 0) return;
        ResetSubScreenDisplay_02020720(subScreenDisplay);
        subScreenDisplay->scrollMode_14_ = 0;
        func_02020838(subScreenDisplay);
        ResetBGVRAMManager_0203b66c(bgVRAMManager);
        allocator->Reset();
        func_0203bd78(oamManager);
        ResetOAMManager_0203bd24(oamManager);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, 0);
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 1, 0);
        UploadBGScreenBuffers_0203ba74(bgVRAMManager);
        for (int i = 0; i < 0x1c; i++) {
            ((OBJSpriteSet::Metatile*)(&subScreenDisplay->metatiles_e8_[i]))->Reset();
        }
        ((OBJSpriteSet*)((char*)&subScreenDisplay->spriteSet_94_))->Reset();
        subScreenDisplay->spriteSet_94_.isSubScreen_50_ = 1;
        subScreenDisplay->spriteSet_94_.pMetatiles_40_ = subScreenDisplay->metatiles_e8_;
        subScreenDisplay->spriteSet_94_.metatileCount_4c_ = 0x1b;
        char* spriteTextManager = (char*)GetSpriteTextManager_0203bd14();
        *(int*)(spriteTextManager + Enum_02021f88_1288) = 0x2000;
        func_0203bd08();
        char* subOAMEntries = (char*)func_0203be4c() + 0x2c0;
        spriteTextManager = (char*)GetSpriteTextManager_0203bd14();
        *(char**)spriteTextManager = subOAMEntries;
        if (func_0201b5d8(*zone)) {
            if (loader->GetTaskStatus(subScreenDisplay->minimapScriptLoadTaskId_9d0_) == 0) return;
        }
        fileData = 0;
        length = 0;
        loader->GetLoadedFileByID(subScreenDisplay->grottoMapSpriteLoadTaskId_a10_, &fileData, &length);
        ((OBJSpriteSet*)((char*)&subScreenDisplay->spriteSet_94_))->LoadFromPAC((void*)((struct PacEntry_02020aec*)fileData), length, (SafeAllocator*)(allocator));
        ((OBJSpriteSet*)((int)((char*)&subScreenDisplay->spriteSet_94_)))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[9]), 1, 1);
        ((OBJSpriteSet*)((int)((char*)&subScreenDisplay->spriteSet_94_)))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)&subScreenDisplay->metatiles_e8_[11]), 1, 1);
        BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->grottoMapSpriteLoadTaskId_a10_);
        subScreenDisplay->grottoMapSpriteLoadTaskId_a10_ = -1;
        loader->GetLoadedFileByID(subScreenDisplay->floorLabelLoadTaskId_a14_, &fileData, &length);
        character = 0;
        if (((int)GetCharBlockFromNitroFile((Nitro2DCharacter**)(&character), (void*)(fileData), length)) != 0) return;
        char* messageWindow = (char*)GetMessageWindow_020421a0();
        char* tileBuffer = *(char**)(messageWindow + Enum_02021f88_96);
        VectorizedInvertedMemcpy(character->pTileData_14_, tileBuffer, character->tileDataSize_10_);
        WaitForVBlank_020c9820();
        CleanInvalidateCacheRange((const void*)(tileBuffer), character->tileDataSize_10_);
        LoadToSubObjVRAM((const void*)((int)tileBuffer), 0x2c20, character->tileDataSize_10_);
        BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->floorLabelLoadTaskId_a14_);
        subScreenDisplay->floorLabelLoadTaskId_a14_ = -1;
        DrawAllPartyMemberPanelTexts_02020aa0(subScreenDisplay);
        subScreenDisplay->imageCount_24_ = 0;
        subScreenDisplay->pieceCount_30_ = 0;
        if (func_0201b5b0(*zone)) {
            strcpy(subScreenDisplay->backgroundImageName_548_, data_020ef649);
            subScreenDisplay->mapScale_38_ = 0x2000;
            subScreenDisplay->floorMapScreen_6c_ = allocator->Allocate(0x800);
            func_02027974(subScreenDisplay, (int)((ActiveGrottoClass*)inline_02021f88_3(inline_02021f88_2(zone)))->floorMap_.pMapAdjacencyData, subScreenDisplay->floorMapScreen_6c_);
            subScreenDisplay->mapOffsetX_18_ = -1;
            subScreenDisplay->mapOffsetY_1c_ = -1;
            Struct_02021f88* group = (Struct_02021f88*)allocator->Allocate(0x14);
            if (group == 0) return;
            group->hasMapPosition_0_ = 0;
            group->zoneCount_2_ = 1;
            group->pZoneIds_4_ = (short*)allocator->Allocate(group->zoneCount_2_ * 2);
            if (group->pZoneIds_4_ == 0) return;
            for (int i = 0; i < group->zoneCount_2_; i++) {
                group->pZoneIds_4_[i] = *zone;
            }
            Struct_02021f88* head = subScreenDisplay->pZoneGroups_754_;
            group->groupNumber_1_ = head ? head->groupNumber_1_ + 1 : 1;
            group->pNext_10_ = subScreenDisplay->pZoneGroups_754_;
            subScreenDisplay->pZoneGroups_754_ = group;
        } else {
#if defined(jpn)
            RunMinimapScript_02020c18(subScreenDisplay, subScreenDisplay->minimapScriptLoadTaskId_9d0_, allocator);
#else
            RunMinimapScript_02020c18(subScreenDisplay, &subScreenDisplay->minimapScriptLoadTaskId_9d0_, allocator);
#endif
        }
        loader->AddFence();
        sprintf(imageInnerFile, data_020ef5b9, subScreenDisplay->backgroundImageName_548_);
        subScreenDisplay->backgroundImageLoadTaskId_9d4_ = loader->QueueLoadFileInGP2(
            *(const char**)((char*)&data_020ef460 + 8 - Enum_02021f88_0_2), imageInnerFile, (SafeAllocator*)0);
        if (func_0201b5d8(*zone)) {
            for (int i = 0; i < subScreenDisplay->imageCount_24_; i++) {
                sprintf(imageInnerFile, data_020ef5b9,
                        subScreenDisplay->pImages_20_[i].pName_4_);
                subScreenDisplay->imageLoadTaskIds_9d8_[i] = loader->QueueLoadFileInGP2(
                    *(const char**)((char*)&data_020ef460 + 8 - Enum_02021f88_0_2), imageInnerFile, (SafeAllocator*)0);
            }
        }
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 2) {
        if (loader->GetTaskStatus(subScreenDisplay->backgroundImageLoadTaskId_9d4_) == 0) return;
        if (func_0201b5d8(*zone)) {
            for (int i = 0; i < subScreenDisplay->imageCount_24_; i++) {
                if (loader->GetTaskStatus(subScreenDisplay->imageLoadTaskIds_9d8_[i]) == 0) return;
            }
        }
#if defined(jpn)
        LoadMinimapBackground_02020fc4(subScreenDisplay, subScreenDisplay->backgroundImageLoadTaskId_9d4_, allocator);
#else
        LoadMinimapBackground_02020fc4(subScreenDisplay, &subScreenDisplay->backgroundImageLoadTaskId_9d4_, allocator);
#endif
        if (func_0201b5b0(*zone)) {
            subScreenDisplay->floorMapFirstTile_70_ = subScreenDisplay->fillByte_74_ + 1;
            char* var29 = inline_02021f88_2(zone);
            ((BGLayer*)(&subScreenDisplay->floorMapLayer_4c_))->Reset();
            subScreenDisplay->floorMapLayer_4c_.isSubScreen_1c_0_ = 1;
            subScreenDisplay->floorMapLayer_4c_.bgIndex_1c_4_ = 0;
            subScreenDisplay->floorMapLayer_4c_.unknown_0_ = subScreenDisplay->floorMapFirstTile_70_ << 5;
            loader->AddFence();
            ActiveGrottoClass* grotto = (ActiveGrottoClass*)(var29 + Enum_02021f88_8192);
            if (grotto->GetActiveGrottoEnviron() == 0) {
                sprintf(environInnerFile, data_020ef654);
            } else {
                sprintf(environInnerFile, data_020ef65d, grotto->GetActiveGrottoEnviron());
            }
            subScreenDisplay->floorMapCharacterLoadTaskId_a18_ = loader->QueueLoadFileInGP2(
                *(const char**)((char*)&data_020ef460 + 8 - Enum_02021f88_0_2), environInnerFile, (SafeAllocator*)0);
            if (grotto->GetActiveGrottoEnviron() == 0) {
                sprintf(environInnerFile, data_020ef668);
            } else {
                sprintf(environInnerFile, data_020ef671, grotto->GetActiveGrottoEnviron());
            }
            subScreenDisplay->floorMapPaletteLoadTaskId_a1c_ = loader->QueueLoadFileInGP2(
                *(const char**)((char*)&data_020ef460 + 8 - Enum_02021f88_0_2), environInnerFile, (SafeAllocator*)0);
        } else {
            func_020210f8((char*)subScreenDisplay, subScreenDisplay->imageLoadTaskIds_9d8_, allocator);
        }
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
    } else if (step == 3) {
        if (func_0201b5b0(*zone)) {
            if (loader->GetTaskStatus(subScreenDisplay->floorMapCharacterLoadTaskId_a18_) == 0) return;
            if (loader->GetTaskStatus(subScreenDisplay->floorMapPaletteLoadTaskId_a1c_) == 0) return;
            characterFileData = 0;
            paletteFileData = 0;
            characterFileSize = 0;
            paletteFileSize = 0;
            loader->GetLoadedFileByID(subScreenDisplay->floorMapCharacterLoadTaskId_a18_, &characterFileData, &characterFileSize);
            characterFileSize = (characterFileSize + 3) & ~3;
            loader->GetLoadedFileByID(subScreenDisplay->floorMapPaletteLoadTaskId_a1c_, &paletteFileData, &paletteFileSize);
            paletteFileSize = (paletteFileSize + 3) & ~3;
            ((BGLayer*)(&subScreenDisplay->floorMapLayer_4c_))->ProcessGraphicsFile((const void*)characterFileData, (SafeAllocator*)allocator, characterFileSize);
            ((BGLayer*)(&subScreenDisplay->floorMapLayer_4c_))->ProcessGraphicsFile((const void*)paletteFileData, (SafeAllocator*)allocator, paletteFileSize);
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->floorMapCharacterLoadTaskId_a18_);
            subScreenDisplay->floorMapCharacterLoadTaskId_a18_ = -1;
            BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->floorMapPaletteLoadTaskId_a1c_);
            subScreenDisplay->floorMapPaletteLoadTaskId_a1c_ = -1;
        }
        func_0202445c(subScreenDisplay);
        RebuildPartyOrders_ov017_02191234(gameResources);
        subScreenDisplay->isRedrawPending_55c_ = 1;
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
