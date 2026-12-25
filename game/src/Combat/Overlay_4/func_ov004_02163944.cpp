#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Grotto/Main/TreasureMapDataStructs.h"
#include "Resource/GameResources.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"

struct Struct_ov004_021636b0 { TreasureMapMetadata maps_0_[99]; DetailedTreasureMapData pageMapDetails_ad4_[8]; unsigned char mapCount_18f4_; char unknown_18f5_[9]; unsigned char isOpening_18fe_; char savedMapImageName_18ff_[17]; int savedDisplayMode_1910_; };
struct Struct_ov004_02171010_2 { Struct_ov004_021636b0* pScreen_0_; void* pTreasureNameBuffer_4_; void* pNounTable_8_; };
struct Struct_ov004_02163944 { unsigned char mapCount_0_; unsigned char unknown_1_; TreasureMapMetadata maps_2_[99]; };
struct Struct_ov004_02163944_2 { char unknown_0_[0x14]; int displayMode_14_; };
struct Struct_ov004_02163944_3 { char unknown_0_[0x26]; char mapImageName_26_[17]; };
struct Struct_ov004_02163944_4 {
#if defined(jpn)
    char unknown_0_[0x1790]; unsigned char isDisplayWindowEnabled_1962_; char unknown_1791_[3];
#else
    char unknown1_0_[0x1962]; unsigned char isDisplayWindowEnabled_1962_; char unknown_1963_;
#endif
    int firstDisplayWindow_1964_[9]; int secondDisplayWindow_1988_[3];
};
struct Struct_ov004_02162dd8 { int unknown_0_; SafeAllocator allocator_4_; };
extern Struct_ov004_02171010_2 gTreasureMapScreen_ov004_02171010;
extern char gTreasureMapNounTablePath_ov004_0217055c[];
extern char gTreasureMapNounTableFileName_ov004_02170572[];
#if defined(jpn)
#define func_ov004_0216342c func_ov004_02163a20
extern "C" {
void func_ov004_02163a20(void*);
}
#endif
extern "C" Struct_ov004_02162dd8* func_ov011_021845f8(void*, int);
extern "C" int LoadTreasureMapLanguageData_020a3844(SafeAllocator*);
extern "C" void func_ov004_0216342c(void*);
extern "C" bool GetTreasureMaps_020ac760(void*);
extern "C" void VectorizedInvertedMemcpy(const void*, void*, unsigned int);
extern "C" void func_ov004_02163530(void*);
extern "C" void SortTreasureMaps_ov004_02163c40(void*);
extern "C" bool func_ov004_021635d0(int*, int*);
extern "C" void InitNounTable_020e526c(void*);
extern "C" void LoadNounTable_020e5604(void*, SafeAllocator*, void*, unsigned int);
extern "C" Struct_ov004_02163944_3* GetZone3D_02012fe4();
extern "C" void SetTreasureMapInfoTextShown_02026420(unsigned char*, unsigned char);
extern "C" void SetTreasureMapInfoAllocator_020263dc(unsigned char*, void*);
extern "C" void ShowTreasureMapDisplay_020dc3b8();
void SetSubBrightness(GameResources*, int, int);
extern "C" void ShowTreasureMapInfo_ov004_021636b0(void*, const char*);
extern "C" char* GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int*, int, int);

// JPN: 0x02163efc; USA/EUR: 0x02163944.
extern "C" ARM int OpenTreasureMapScreen_ov004_02163944(void* menu) {
    Struct_ov004_02162dd8* heap = func_ov011_021845f8(menu, 0);
    if (!heap) return 0;
    SafeAllocator* allocator = &heap->allocator_4_;
    if (!allocator) return 0;
    LoadTreasureMapLanguageData_020a3844(allocator);
    gTreasureMapScreen_ov004_02171010.pScreen_0_ = (Struct_ov004_021636b0*)allocator->Allocate(sizeof(Struct_ov004_021636b0));
    if (!gTreasureMapScreen_ov004_02171010.pScreen_0_) return 0;
    func_ov004_0216342c(gTreasureMapScreen_ov004_02171010.pScreen_0_);
    gTreasureMapScreen_ov004_02171010.pScreen_0_->isOpening_18fe_ = 1;
#if !defined(jpn)
    gTreasureMapScreen_ov004_02171010.pTreasureNameBuffer_4_ = func_ov011_021845f8(menu, 4)->allocator_4_.Allocate(0x333);
    memset(gTreasureMapScreen_ov004_02171010.pTreasureNameBuffer_4_, 0, 0x333);
#endif
    Struct_ov004_02163944 treasureMaps;
    if (GetTreasureMaps_020ac760(&treasureMaps)) {
        gTreasureMapScreen_ov004_02171010.pScreen_0_->mapCount_18f4_ = treasureMaps.mapCount_0_;
        for (int i = 0; i < 99; i++) VectorizedInvertedMemcpy(&treasureMaps.maps_2_[i], &gTreasureMapScreen_ov004_02171010.pScreen_0_->maps_0_[i], 0x1c);
    }
    func_ov004_02163530(menu);
    SortTreasureMaps_ov004_02163c40(menu);
    int page = 0;
    int row = 0;
    if (!func_ov004_021635d0(&page, &row)) { page = 0; row = 0; }
    for (int i = 0; i < 8; i++) {
        ExportDetailedTreasureMapData(&gTreasureMapScreen_ov004_02171010.pScreen_0_->maps_0_[i + page * 8], &gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i], true, 0);
    }
#if !defined(jpn)
    Struct_ov004_02162dd8* nounTableHeap = func_ov011_021845f8(menu, 3);
    if (!nounTableHeap) return 0;
    gTreasureMapScreen_ov004_02171010.pNounTable_8_ = nounTableHeap->allocator_4_.Allocate(12);
    InitNounTable_020e526c(gTreasureMapScreen_ov004_02171010.pNounTable_8_);
    BackgroundLoader::AddLockGlobal();
    unsigned int fileSize = 0;
    void* fileData = ExtractFileFromGP2((const char*)(gTreasureMapNounTablePath_ov004_0217055c), (const char*)(gTreasureMapNounTableFileName_ov004_02170572), (unsigned int*)(&fileSize));
    LoadNounTable_020e5604(gTreasureMapScreen_ov004_02171010.pNounTable_8_, &nounTableHeap->allocator_4_, fileData, fileSize);
    BackgroundLoader::RemoveLockGlobal();
#endif
    Struct_ov004_02163944_3* zone3D = GetZone3D_02012fe4();
    Struct_ov004_02163944_2* subScreenDisplay = (Struct_ov004_02163944_2*)GetGameResources()->unknown_ptr_36d0;
    gTreasureMapScreen_ov004_02171010.pScreen_0_->savedDisplayMode_1910_ = subScreenDisplay->displayMode_14_;
    strcpy(gTreasureMapScreen_ov004_02171010.pScreen_0_->savedMapImageName_18ff_, zone3D->mapImageName_26_);
    SetTreasureMapInfoTextShown_02026420((unsigned char*)subScreenDisplay, 1);
    SetTreasureMapInfoAllocator_020263dc((unsigned char*)subScreenDisplay, allocator);
    ShowTreasureMapDisplay_020dc3b8();
    GameResources* gameResources = GetGameResources();
    if (IsBrightnessWithinValidRange((GameResources*)gameResources, true)) SetSubBrightness(gameResources, -16, 0);
    ShowTreasureMapInfo_ov004_021636b0(menu, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[row].mapImageName_);
    Struct_ov004_02163944_4* messageWindow = (Struct_ov004_02163944_4*)GetMessageWindow_020421a0();
    ResetMessageWindow_02043204((char*)messageWindow);
    messageWindow->isDisplayWindowEnabled_1962_ = 1;
    SetDisplayWindowInsideLayers_020e2d24(messageWindow->firstDisplayWindow_1964_, 9, 1);
    SetDisplayWindowInsideLayers_020e2d24(messageWindow->secondDisplayWindow_1988_, 25, 1);
    gTreasureMapScreen_ov004_02171010.pScreen_0_->isOpening_18fe_ = 0;
    return 0;
}
