#include <globaldefs.h>
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "Resource/MessageSystem.h"
#include "Grotto/Main/TreasureMapDataStructs.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

struct Struct_ov004_02163c40 {
    TreasureMapMetadata maps_0_[99];
    DetailedTreasureMapData unknown_ad4_[8];
    unsigned char mapCount_18f4_;
    char unknown_18f5_[5];
    unsigned char sortOrder_18fa_;
    char unknown_18fb_[3];
    unsigned char isOpening_18fe_;
};
struct Struct_ov004_02163c40_2 { char unknown_0_[0xc]; unsigned char flags_c_; char unknown_d_[0x38 - 0xd]; unsigned short stringId_38_; };
struct SoundEffectManager_02108760;
extern Struct_ov004_02163c40* gTreasureMapScreen_ov004_02171010;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
#if defined(jpn)
extern unsigned short data_ov004_02170660[3];
#else
extern unsigned short data_ov004_0216fef8[3];
#endif
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" int PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_ov004_02163478(Struct_ov004_02163c40*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" Struct_ov004_02163c40_2* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" short func_ov023_021f6f10(void*);
extern "C" void func_ov023_021f6680(void*, int);
extern "C" void func_ov023_021f6600(void*, int, int);
extern "C" void RefreshTreasureMapList_ov004_02164084(void*);

// USA: SortTreasureMaps_ov004_02163c40
// JPN: 0x02164150.
extern "C" ARM int SortTreasureMaps_ov004_02163c40(void* menu) {
    TreasureMapMetadata unsortedMaps[99];
    unsigned short mapIndices[99];
    unsigned short sortKeys[99];
    DetailedTreasureMapData mapDetails;
    unsigned short sortOrderStringIds[3];
    int j;
    int k;
    int lastSwapIndex;
    int sortEnd;
    int sortStart;
    unsigned short sortOrderStringId;
    int isBrightnessTransitionActive = IsBrightnessTransitionActive(GetGameResources());
    if (isBrightnessTransitionActive && !gTreasureMapScreen_ov004_02171010->isOpening_18fe_) return 0;
    if (!gTreasureMapScreen_ov004_02171010->mapCount_18f4_) return 0;
    if (GetMessageWindow_020421a0()->isOpen_998_) return 0;
    if (!gTreasureMapScreen_ov004_02171010->isOpening_18fe_) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    }
#if defined(jpn)
    COPY_ARRAY(sortOrderStringIds, data_ov004_02170660);
#else
    COPY_ARRAY(sortOrderStringIds, data_ov004_0216fef8);
#endif
    sortOrderStringId = sortOrderStringIds[gTreasureMapScreen_ov004_02171010->sortOrder_18fa_];
    VectorizedInvertedMemcpy(gTreasureMapScreen_ov004_02171010, unsortedMaps, sizeof(unsortedMaps));
    for (int i = 0; i < 99; i++) mapIndices[i] = i;
    for (unsigned int i = 0; i < 99; i++) {
        if (static_cast<int>(i) >= gTreasureMapScreen_ov004_02171010->mapCount_18f4_) {
            sortKeys[i] = 0xffff;
        } else {
            sortKeys[i] = 0;
            mapDetails.Clear();
            ExportDetailedTreasureMapData(&gTreasureMapScreen_ov004_02171010->maps_0_[i], &mapDetails, false, 0);
            if (gTreasureMapScreen_ov004_02171010->sortOrder_18fa_ == 0) {
                sortKeys[i] += mapDetails.discoveryState_ * 1000;
                if (mapDetails.mapType_ == 1) sortKeys[i] += mapDetails.regular_.level_ * 10;
                else if (mapDetails.mapType_ == 2) sortKeys[i] += mapDetails.legacy_.level_ * 10;
                sortKeys[i] += mapDetails.mapType_;
            } else if (gTreasureMapScreen_ov004_02171010->sortOrder_18fa_ == 1) {
                if (mapDetails.mapType_ == 1) sortKeys[i] += mapDetails.regular_.level_ * 10;
                else if (mapDetails.mapType_ == 2) sortKeys[i] += mapDetails.legacy_.level_ * 10;
                sortKeys[i] += mapDetails.mapType_;
            } else if (gTreasureMapScreen_ov004_02171010->sortOrder_18fa_ == 2) {
                sortKeys[i] += (2 - mapDetails.mapType_) * 1000;
                sortKeys[i] += mapDetails.discoveryState_ * 100;
                if (mapDetails.mapType_ == 1) sortKeys[i] += mapDetails.regular_.level_;
                else if (mapDetails.mapType_ == 2) sortKeys[i] += mapDetails.legacy_.level_;
            }
            mapDetails.BlankFunction();
        }
    }
    sortStart = 0;
    sortEnd = 98;
    while (sortEnd > sortStart) {
        lastSwapIndex = 0;
        for (j = sortStart; j < sortEnd; j++) {
            unsigned short nextKey = sortKeys[j + 1];
            unsigned short key = sortKeys[j];
            if (key > nextKey) {
                unsigned short mapIndex = mapIndices[j];
                unsigned short nextMapIndex = mapIndices[j + 1];
                sortKeys[j] = nextKey;
                lastSwapIndex = j;
                mapIndices[j] = nextMapIndex;
                sortKeys[j + 1] = key;
                mapIndices[j + 1] = mapIndex;
            }
        }
        sortEnd = lastSwapIndex;
        sortStart++;
        for (k = sortEnd; k >= sortStart; k--) {
            unsigned short currentKey = sortKeys[k];
            unsigned short previousKey = sortKeys[k - 1];
            if (previousKey > currentKey) {
                unsigned short previousMapIndex = mapIndices[k - 1];
                unsigned short currentMapIndex = mapIndices[k];
                sortKeys[k - 1] = currentKey;
                lastSwapIndex = k;
                mapIndices[k - 1] = currentMapIndex;
                sortKeys[k] = previousKey;
                mapIndices[k] = previousMapIndex;
            }
        }
        sortStart = lastSwapIndex;
    }
    for (int i = 0; i < 99; i++) {
        VectorizedInvertedMemcpy(&unsortedMaps[mapIndices[i]], &gTreasureMapScreen_ov004_02171010->maps_0_[i], sizeof(TreasureMapMetadata));
    }
    func_ov004_02163478(gTreasureMapScreen_ov004_02171010);
    Struct_ov004_02163c40_2* sortOrderLabel = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x35);
    if (sortOrderLabel && func_ov023_021f6f10(sortOrderLabel) == 8) sortOrderLabel->stringId_38_ = sortOrderStringId;
#if defined(jpn)
    Struct_ov004_02163c40_2* sortOrderWindow = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x16);
    if (!sortOrderWindow) return 0;
    if (func_ov023_021f6f10(sortOrderWindow) != 6) return 0;
    RedrawMenuWindow_ov023_021f809c(sortOrderWindow, menu);
    sortOrderWindow->flags_c_ &= ~8;
#else
    func_ov023_021f6680(menu, 0x16);
    func_ov023_021f6600(menu, 0x16, 8);
#endif
    RefreshTreasureMapList_ov004_02164084(menu);
    return 0;
}
