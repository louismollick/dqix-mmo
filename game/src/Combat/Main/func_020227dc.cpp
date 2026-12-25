#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/MapDisplay.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Script.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" char* func_0203bd08(void);
extern "C" ARM void* GetBGVRAMManager_0203b628(void);

extern "C" void FadeOutSubScreen_02021428(void* subScreenDisplay, int duration);
extern "C" void SetUpSubScreenBackgrounds_020209d0(void* subScreenDisplay);
extern "C" void ResetBGVRAMManager_0203b66c(char* bgVRAMManager);
extern "C" void func_0203bd78(char* arg0);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);

extern "C" int AppendBGCharacterData_0203b784(int* bgVRAMManager, int isSubScreen, int bgIndex, int characterData, unsigned int size, unsigned int tileCount);
extern "C" void FillBGScreenBuffer_0203b718(void* bgVRAMManager, int screen, int bg, int fillByte);
extern "C" void UploadBGScreenBuffers_0203ba74(void* bgVRAMManager);


extern "C" void DrawAllPartyMemberPanelTexts_02020aa0(void* subScreenDisplay);

struct Struct_02020fc4;
extern "C" void func_0203bb1c(struct Struct_02020fc4* arg0);

struct Struct_02020fc4_2;
extern "C" void func_0203bb3c(struct Struct_02020fc4_2* arg0, char* arg1, SafeAllocator* arg2, int arg3, unsigned short arg4);

struct BGImage_02020fc4_3;
extern "C" void DrawBGImage_0203bcb8(struct BGImage_02020fc4_3* image, int x, int y);

struct Struct_0201f040 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    char unknown_2c_[0x400];
    unsigned char unknown_42c_;
};

struct Struct_02013fb4;
struct Struct_0201f040_2;

struct Struct_0201f040_3;

extern "C" void func_0202445c(void* arg0);
extern "C" void RebuildPartyOrders_ov017_02191234(void* gameResources);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void DrawSubScreenDisplay_0202343c(void* display);
extern "C" void InvalidatePartyMapIcons_02026b7c(unsigned char* subScreenDisplay);
extern "C" void UpdatePartyMapIcons_02026bdc(void* subScreenDisplay, int isInvalidationCleared);

extern char data_020ef67c;
extern int data_020ef460;
extern char data_020ef692;
extern char data_020ef69f;
extern int data_020ef498;
extern char data_020ef6b5;

#if defined(jpn)
enum { Enum_020227dc_172 = 0xac, Enum_020227dc_0_2 = 4 };
#else
enum { Enum_020227dc_0 = 0, Enum_020227dc_0_2 = 0 };
#endif

struct Struct_020fdc4c_7 {
    char unknown_0_[0x8 - Enum_020227dc_0_2];
    void* pAllocator_8_;
    char unknown_c_[0x10 - 0xc];
    void* pSubScreenDisplay_10_;
};
extern struct Struct_020fdc4c_7 data_020fdc4c;

// USA: LoadWorldMapDisplay_020227dc
extern "C" ARM void LoadWorldMapDisplay_020227dc(Struct_02020554* subScreenDisplay) {
    GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    unsigned short* zone = GetZone3D_02012fe4();
    char* gameResources = ((char*)GetGameResources());
    char* oamManager = func_0203bd08();
    void* bgVRAMManager = GetBGVRAMManager_0203b628();
    int i;
    SafeAllocator* allocator = (SafeAllocator*)(gameResources + 0x128);

    if (subScreenDisplay->step_9c2_ == 0) {
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        loader->AddFence();
        subScreenDisplay->worldMapSpriteLoadTaskId_a24_ = loader->QueueLoadFile(&data_020ef67c, 0);
        subScreenDisplay->worldMapImageLoadTaskId_a20_ = loader->QueueLoadFileInGP2((const char*)(*(int*)((char*)&data_020ef460 + 8 - Enum_020227dc_0_2)), &data_020ef692, 0);
        subScreenDisplay->worldMapScriptLoadTaskId_a28_ = loader->QueueLoadFile(&data_020ef69f, 0);
        subScreenDisplay->step_9c2_ = subScreenDisplay->step_9c2_ + 1;
        return;
    }

    if (subScreenDisplay->step_9c2_ != 1) return;

    if (loader->GetTaskStatus(subScreenDisplay->worldMapSpriteLoadTaskId_a24_) == 0) return;
    if (loader->GetTaskStatus(subScreenDisplay->worldMapImageLoadTaskId_a20_) == 0) return;
    if (loader->GetTaskStatus(subScreenDisplay->worldMapScriptLoadTaskId_a28_) == 0) return;

    FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
    if (IsBrightnessWithinValidRange((GameResources*)gameResources, true) != 0) return;

    ResetSubScreenDisplay_02020720(subScreenDisplay);
    SetUpSubScreenBackgrounds_020209d0(subScreenDisplay);
    ResetBGVRAMManager_0203b66c((char*)bgVRAMManager);
    allocator->Reset();
    func_0203bd78(oamManager);
    ResetOAMManager_0203bd24(oamManager);

    char blankTile[0x20];
    memset(blankTile, 0, 0x20);
    AppendBGCharacterData_0203b784((int*)bgVRAMManager, 1, 1, (int)blankTile, 0x20, 1);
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
    subScreenDisplay->scrollMode_14_ = 1;
#if defined(jpn)
    LoadMinimapSprites_02020aec(subScreenDisplay, subScreenDisplay->worldMapSpriteLoadTaskId_a24_, allocator);
#else
    LoadMinimapSprites_02020aec(subScreenDisplay, &subScreenDisplay->worldMapSpriteLoadTaskId_a24_, allocator);
#endif

    DrawAllPartyMemberPanelTexts_02020aa0(subScreenDisplay);
    subScreenDisplay->imageCount_24_ = 1;
    subScreenDisplay->pieceCount_30_ = 1;

    void* fileData = 0;
    unsigned int length = 0;
    loader->GetLoadedFileByID(subScreenDisplay->worldMapImageLoadTaskId_a20_, &fileData, &length);

    subScreenDisplay->pImages_20_ = (Struct_020210f8*)allocator->Allocate(sizeof(Struct_020210f8));
    func_0203bb1c((struct Struct_02020fc4*)((char*)subScreenDisplay->pImages_20_ + 8));

    func_0203bb3c((struct Struct_02020fc4_2*)((char*)subScreenDisplay->pImages_20_ + 8), (char*)fileData, allocator, 1, 0);
    DrawBGImage_0203bcb8((struct BGImage_02020fc4_3*)((char*)subScreenDisplay->pImages_20_ + 8), 0, 0);

    BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->worldMapImageLoadTaskId_a20_);
    subScreenDisplay->worldMapImageLoadTaskId_a20_ = -1;

    loader->GetLoadedFileByID(subScreenDisplay->worldMapScriptLoadTaskId_a28_, &fileData, &length);

    struct Struct_0201f040 script;
    data_020fdc4c.pSubScreenDisplay_10_ = subScreenDisplay;
    data_020fdc4c.pAllocator_8_ = allocator;
    ((Script*)&script)->Initialize();
    ((Script*)&script)->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_020ef498);
    ((Script*)((struct Struct_0201f040_2*)&script))->Load((struct Struct_02013fb4*)fileData, (int)length);
    ((Script*)((struct Struct_0201f040_3*)&script))->Execute();

    if (*zone == 10000 || *zone == 10100) {
        subScreenDisplay->isMinimapNameChanged_12_ = 1;
        subScreenDisplay->hasLoadedTreasureMarkers_779_ = 0;
        subScreenDisplay->isTreasureMarkerShown_9ba_ = 0;
        strcpy(subScreenDisplay->minimapName_2_, &data_020ef6b5);
    }

    BackgroundLoader::GetInstance()->RemoveTask(subScreenDisplay->worldMapScriptLoadTaskId_a28_);
    subScreenDisplay->worldMapScriptLoadTaskId_a28_ = -1;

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
