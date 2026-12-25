#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/DetailedTreasureMapData.h"
#include "Resource/GameResources.h"
#include "std_library_functions.h"

struct MenuGrid_ov004_021549e4_2;
struct Struct_0202656c;
struct StringList_02072a68_2;

struct Struct_ov004_021636b0 {
    TreasureMapMetadata maps_0_[99];
    DetailedTreasureMapData pageMapDetails_ad4_[8];

    DetailedTreasureMapData::RegularMapData* inline_ov004_021636b0(int arg0) {
        return &pageMapDetails_ad4_[arg0].regular_;
    }

    DetailedTreasureMapData::LegacyBossMapData* inline_ov004_021636b0_2(int arg0) {
        return &pageMapDetails_ad4_[arg0].legacy_;
    }
};

struct Struct_ov004_02171010 {
    Struct_ov004_021636b0* pScreen_0_;
    char* pTreasureNameBuffer_4_;
    void* pNounTable_8_;
};

extern struct Struct_ov004_02171010 gTreasureMapScreen_ov004_02171010;

extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" struct StringList_02072a68_2* GetMenuObjectStringList_ov023_021fa598(void* object);
extern "C" int func_ov004_0216f8c0(unsigned short arg0);
extern "C" void func_02046608(int arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void* __clear(void* arg0, int arg1);

extern "C" unsigned int func_ov023_021f6f10(void* arg0);
extern "C" int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
extern "C" void SetSubScreenMapName_02026428(void* display, const char* mapName);
extern "C" void SetSubScreenMapLevel_02026470(void* display, int level);
extern "C" void SetTreasureMapInfoDiscoveredBy_020264e4(char* display, char* discoveredBy);
extern "C" void SetTreasureMapInfoClearedBy_02026528(char* display, char* clearedBy);
extern "C" void SetTreasureMapInfoMinTurns_0202656c(struct Struct_0202656c* display, int minTurns);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void SetTreasureMapInfoTreasure_020265a8(char* display, int row, const char* treasureName, int dropRate);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" void* FindNounInTable_020e5294(void* nounTable, int nounId);
extern "C" void SetTreasureMapInfoRedrawPending_020263c8(unsigned char* display, int isPending);
extern "C" void SetTreasureMapInfoVisible_02026418(unsigned char* display, unsigned char isVisible);
extern "C" void func_020dc3d4(void);

#if defined(jpn)
extern "C" int func_ov004_0216ff54(unsigned short arg0, char* arg1);
extern "C" void func_02041f50(const char* arg0, char* arg1);
#endif

// USA: ShowTreasureMapInfo_ov004_021636b0
extern "C" ARM void ShowTreasureMapInfo_ov004_021636b0(void* menu, const char* mapImageName) {
#if !defined(jpn)
    char var0[0x80];
#endif
    char capitalizedName[0x80];

    char* zone3D = (char*)GetZone3D_02012fe4();
#if !defined(jpn)
    DetailedTreasureMapData* mapDetails;
#endif
    void* objectList;
    char* treasureName;
    struct StringList_02072a68_2* stringList;
    unsigned char* subScreenDisplay;
    GameResources* gameResources = GetGameResources();
    subScreenDisplay = (unsigned char*)gameResources->unknown_ptr_36d0;
    strcpy(zone3D + 0x26, mapImageName);
    func_020dc3d4();
    SetTreasureMapInfoVisible_02026418(subScreenDisplay, 1);
    *(int*)(subScreenDisplay + 0x14) = 1;

    void* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xa);
    if (grid == NULL) return;
    if (func_ov023_021f6f10(grid) != 7) return;

    int cursorRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)grid);
#if !defined(jpn)
    mapDetails = &gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow];
#endif

#if defined(jpn)
    if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].mapType_ == 1) {
        SetSubScreenMapName_02026428(subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_021636b0(cursorRow)->nameNoLevel_);
        SetSubScreenMapLevel_02026470(subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].regular_.level_);
    } else if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].mapType_ == 2) {
        SetSubScreenMapName_02026428(subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_021636b0_2(cursorRow)->mapNameNoLevel_);
        SetSubScreenMapLevel_02026470(subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].legacy_.level_);
    }
    SetTreasureMapInfoDiscoveredBy_020264e4((char*)subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].discoveredBy_);
    SetTreasureMapInfoClearedBy_02026528((char*)subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].clearedBy_);
    if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].mapType_ == 2) {
        SetTreasureMapInfoMinTurns_0202656c((struct Struct_0202656c*)subScreenDisplay, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].legacy_.minTurns_);
    }

#else
    if (mapDetails->mapType_ == 1) {
        SetSubScreenMapName_02026428(subScreenDisplay, mapDetails->regular_.nameNoLevel_);
        SetSubScreenMapLevel_02026470(subScreenDisplay, mapDetails->regular_.level_);
    } else if (mapDetails->mapType_ == 2) {
        SetSubScreenMapName_02026428(subScreenDisplay, mapDetails->legacy_.mapNameNoLevel_);
        SetSubScreenMapLevel_02026470(subScreenDisplay, mapDetails->legacy_.level_);
    }
    SetTreasureMapInfoDiscoveredBy_020264e4((char*)subScreenDisplay, mapDetails->discoveredBy_);
    SetTreasureMapInfoClearedBy_02026528((char*)subScreenDisplay, mapDetails->clearedBy_);
    if (mapDetails->mapType_ == 2) {
        SetTreasureMapInfoMinTurns_0202656c((struct Struct_0202656c*)subScreenDisplay, mapDetails->legacy_.minTurns_);
    }

#endif

    objectList = GetMenuObjectList_ov011_021849c8(menu);
#if defined(jpn)
    void* var11 = FindMenuObjectById_ov023_021f6880(objectList, 0x258);
    if (var11 == NULL) return;
    if (func_ov023_021f6f10(var11) != 4) return;
    stringList = GetMenuObjectStringList_ov023_021fa598(var11);
    for (int var12 = 0; var12 < 3; var12++) {
        __clear(capitalizedName, sizeof(capitalizedName));
        if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].discoveredTreasures_[var12] == 0) {
            SetTreasureMapInfoTreasure_020265a8((char*)subScreenDisplay, (unsigned char)var12, NULL, gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].treasureDropRates_[var12]);
            continue;
        }
        if (!func_ov004_0216ff54(gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].treasureItemIDs_[var12], capitalizedName)) {
            const char* var13 = (const char*)FindStringInList_02072a68(stringList, (short)gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].treasureItemIDs_[var12]);
            if (var13 != NULL) {
                func_02041f50(var13, capitalizedName);
            }
        }
        unsigned char var14 = gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[cursorRow].treasureDropRates_[var12];
        SetTreasureMapInfoTreasure_020265a8((char*)subScreenDisplay, (unsigned char)var12, capitalizedName, var14);
    }
#else
    memset(gTreasureMapScreen_ov004_02171010.pTreasureNameBuffer_4_, 0, 0x333);

    for (int i = 0; i < 3; i++) {
        __clear(var0, 0x80);
        __clear(capitalizedName, 0x80);
        int messageWindow = GetMessageWindow_020421a0();
        if (mapDetails->discoveredTreasures_[i] == 0) {
            SetTreasureMapInfoTreasure_020265a8((char*)subScreenDisplay, (unsigned char)i, NULL, mapDetails->treasureDropRates_[i]);
            continue;
        }

        treasureName = gTreasureMapScreen_ov004_02171010.pTreasureNameBuffer_4_ + i * 0x80;
        memset(treasureName, 0, 0x80);
        int treasureStringId = func_ov004_0216f8c0(mapDetails->treasureItemIDs_[i]);
        if (treasureStringId != 0) {
            void* stringListObject = FindMenuObjectById_ov023_021f6880(objectList, 0x32);
            if (stringListObject == NULL) return;
            if (func_ov023_021f6f10(stringListObject) != 4) return;
            struct StringList_02072a68_2* stringList = GetMenuObjectStringList_ov023_021fa598(stringListObject);
            CopyCapitalizedText_0206819c((const char*)FindStringInList_02072a68(stringList, (short)treasureStringId), capitalizedName, 0);
            func_02046608(messageWindow, 0, capitalizedName, treasureName, 0x60, 0, 0);
        } else {
            char** noun = (char**)FindNounInTable_020e5294(gTreasureMapScreen_ov004_02171010.pNounTable_8_, (short)mapDetails->treasureItemIDs_[i]);
            CopyCapitalizedText_0206819c(*noun, capitalizedName, 0);
            func_02046608(messageWindow, 0, capitalizedName, treasureName, 0x60, 0, 0);
        }
        SetTreasureMapInfoTreasure_020265a8((char*)subScreenDisplay, (unsigned char)i, treasureName, mapDetails->treasureDropRates_[i]);
    }

#endif
    SetTreasureMapInfoRedrawPending_020263c8(subScreenDisplay, 1);
}
