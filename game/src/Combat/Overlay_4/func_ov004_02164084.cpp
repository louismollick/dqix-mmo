#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Grotto/Main/TreasureMapDataStructs.h"

struct Struct_ov004_021636b0 {
    TreasureMapMetadata maps_0_[99];
    DetailedTreasureMapData pageMapDetails_ad4_[8];
    unsigned char mapCount_18f4_;
    char unknown_18f5_;
    short page_18f6_;
    short pageCount_18f8_;
#if defined(jpn)
    DetailedTreasureMapData::RegularMapData* inline_ov004_02164084_57(int arg0) { return &pageMapDetails_ad4_[arg0].regular_; }
    DetailedTreasureMapData::LegacyBossMapData* inline_ov004_02164084_58(int arg0) { return &pageMapDetails_ad4_[arg0].legacy_; }
#endif
};
struct Struct_ov004_02171010_2 { Struct_ov004_021636b0* pScreen_0_; void* pTreasureNameBuffer_4_; void* pNounTable_8_; };
struct Struct_ov004_02162dd8 {
    int unknown_0_;
    SafeAllocator allocator_4_;
    SafeAllocator* inline_ov004_02164084_48() { return &allocator_4_; }
};

struct MenuGrid_ov004_02153e20 {
    char unknown_0_[0x5c];
    short page_5c_;
    short pageCount_5e_;
    char unknown_60_;
    unsigned char isConfirmSoundEnabled_61_;
};

class Struct_ov004_02164084 {
public:
    virtual void inline_ov004_02164084_49();
    virtual void inline_ov004_02164084_50();
    virtual void inline_ov004_02164084_51();
    virtual void inline_ov004_02164084_52();
    virtual void inline_ov004_02164084_53();
    virtual void inline_ov004_02164084_54();
    virtual void inline_ov004_02164084_55();
    virtual void inline_ov004_02164084_56();
    virtual void inline_ov004_02164084();
    virtual void inline_ov004_02164084_2();
    virtual void inline_ov004_02164084_3();
    virtual void inline_ov004_02164084_4();
    virtual void inline_ov004_02164084_5();
    virtual void inline_ov004_02164084_6();
    virtual void inline_ov004_02164084_7();
    virtual void inline_ov004_02164084_8();
    virtual void inline_ov004_02164084_9();
    virtual void inline_ov004_02164084_10();
    virtual void inline_ov004_02164084_11();
    virtual void inline_ov004_02164084_12();
    virtual void inline_ov004_02164084_13();
    virtual void inline_ov004_02164084_14();
    virtual void inline_ov004_02164084_15();
    virtual void inline_ov004_02164084_16();
    virtual void inline_ov004_02164084_17();
    virtual void inline_ov004_02164084_18();
    virtual void inline_ov004_02164084_19();
    virtual void inline_ov004_02164084_20();
    virtual void inline_ov004_02164084_21();
    virtual void inline_ov004_02164084_22();
    virtual void inline_ov004_02164084_23();
    virtual void inline_ov004_02164084_24();
    virtual void inline_ov004_02164084_25();
    virtual void inline_ov004_02164084_26();
    virtual void inline_ov004_02164084_27();
    virtual void inline_ov004_02164084_28();
    virtual void inline_ov004_02164084_29();
    virtual void inline_ov004_02164084_30();
    virtual void inline_ov004_02164084_31();
    virtual void inline_ov004_02164084_32();
    virtual void inline_ov004_02164084_33();
    virtual void inline_ov004_02164084_34();
    virtual void inline_ov004_02164084_35();
    virtual void inline_ov004_02164084_36();
    virtual void inline_ov004_02164084_37();
    virtual void inline_ov004_02164084_38();
    virtual void inline_ov004_02164084_39();
    virtual void inline_ov004_02164084_40();
    virtual void inline_ov004_02164084_41();
    virtual void inline_ov004_02164084_42();
    virtual void inline_ov004_02164084_43();
    virtual void inline_ov004_02164084_44();
    virtual void inline_ov004_02164084_45();
    virtual void inline_ov004_02164084_46();
    virtual void inline_ov004_02164084_47(int arg0);

    char unknown_4_[8];
    unsigned char flags_c_;
    char unknown_d_[0x13];
    char* pText_20_;
    char unknown_24_[0xe0];
    short page_104_;
    short pageCount_106_;
};

extern Struct_ov004_02171010_2 gTreasureMapScreen_ov004_02171010;
extern char data_ov004_02170584[];
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" Struct_ov004_02164084* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void*);
extern "C" void func_ov023_021f65d4(void*, int, int);
extern "C" void MoveMenuGridCursorToFilledCell_ov023_021f9d14(void*, void*);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
extern "C" Struct_ov004_02162dd8* func_ov011_021845f8(void*, int);
extern "C" void func_ov004_021634b8(void*, int, int);
extern "C" void SetMenuGridCell_ov023_021f9b30(MenuGrid_ov004_02153e20*, unsigned short, unsigned short, unsigned int);
extern "C" void func_ov023_021f6600(void*, int, int);
extern "C" int GetCanvassMapAndChoosingFlag_020119f8(char*, void*);
struct Struct_02011930;
extern "C" int GetTreasureMapRequest_02011930(void*, Struct_02011930*, void*, void*);
#if defined(jpn)
#define data_ov004_02170584 data_ov004_02170e18
extern char data_ov004_02170e18[];
extern char data_ov004_02170e2c[];
extern char data_ov004_02170e33[];
extern char data_ov004_02170e3a[];
#endif

// USA: RefreshTreasureMapList_ov004_02164084
extern "C" ARM int RefreshTreasureMapList_ov004_02164084(void* menu) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    MenuGrid_ov004_02153e20* grid = (MenuGrid_ov004_02153e20*)FindMenuObjectById_ov023_021f6880(objectList, 10);
    if (!grid) return 0;
    if (func_ov023_021f6f10(grid) != 7) return 0;
    short page = gTreasureMapScreen_ov004_02171010.pScreen_0_->page_18f6_;
    short pageCount = gTreasureMapScreen_ov004_02171010.pScreen_0_->pageCount_18f8_;
    grid->page_5c_ = page;
    grid->pageCount_5e_ = pageCount;
    BackgroundLoader::AddLockGlobal();
    Struct_ov004_02162dd8* heap = func_ov011_021845f8(menu, 0);
    if (!heap) return 0;
    SafeAllocator* const allocator = heap->inline_ov004_02164084_48();
    if (!allocator) return 0;
    unsigned char* legacyStatsData = (unsigned char*)allocator->Allocate(0x8000);
    unsigned int fileSize = 0;
    if (!LoadFileIntoMemory(data_ov004_02170584, legacyStatsData, &fileSize)) {
        BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    for (int i = 0; i < 8; i++) {
        int mapIndex = i + gTreasureMapScreen_ov004_02171010.pScreen_0_->page_18f6_ * 8;
        Struct_ov004_02164084* nameLabel = FindMenuObjectById_ov023_021f6880(objectList, i + 0x3c);
        if (!nameLabel) continue;
        if (func_ov023_021f6f10(nameLabel) != 8) return 0;
        Struct_ov004_02164084* levelLabel = FindMenuObjectById_ov023_021f6880(objectList, i + 0x46);
        if (!levelLabel) continue;
        if (func_ov023_021f6f10(levelLabel) != 8) return 0;
#if defined(jpn)
        Struct_ov004_02164084* var20 = FindMenuObjectById_ov023_021f6880(objectList, i + 0x50);
        if (!var20) continue;
        if (func_ov023_021f6f10(var20) != 8) return 0;
        gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].BlankFunction();
#else
        func_ov023_021f65d4(menu, i + 0x226, 8);
        func_ov004_021634b8(menu, i + 0x226, 0);
        func_ov023_021f65d4(menu, i + 0x230, 8);
        func_ov004_021634b8(menu, i + 0x230, 0);
        func_ov023_021f65d4(menu, i + 0x23a, 8);
        func_ov004_021634b8(menu, i + 0x23a, 0);
        DetailedTreasureMapData* mapDetails = &gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i];
        mapDetails->BlankFunction();
#endif
        nameLabel->pText_20_ = 0;
        nameLabel->flags_c_ |= 8;
        SetMenuGridCell_ov023_021f9b30(grid, 0, i & 0xffff, 0);
        levelLabel->pText_20_ = 0;
        levelLabel->flags_c_ |= 8;
#if defined(jpn)
        SetMenuGridCell_ov023_021f9b30(grid, 0, i, 1);
        var20->pText_20_ = 0;
        var20->flags_c_ |= 8;
        SetMenuGridCell_ov023_021f9b30(grid, 0, i, 2);
#endif
        if (mapIndex >= gTreasureMapScreen_ov004_02171010.pScreen_0_->mapCount_18f4_) continue;
        ExportDetailedTreasureMapData(&gTreasureMapScreen_ov004_02171010.pScreen_0_->maps_0_[mapIndex], &gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i], true, legacyStatsData);
        nameLabel->flags_c_ &= ~8;
        SetMenuGridCell_ov023_021f9b30(grid, (unsigned short)(i + 0x3c), (unsigned short)i, 0);
        levelLabel->flags_c_ &= ~8;
#if defined(jpn)
        SetMenuGridCell_ov023_021f9b30(grid, (unsigned short)(i + 0x46), i, 1);
        if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].mapType_ == 1) {
            nameLabel->pText_20_ = gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_02164084_57(i)->nameNoLevel_;
            levelLabel->pText_20_ = gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_02164084_57(i)->levelString_;
        } else if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].mapType_ == 2) {
            nameLabel->pText_20_ = gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_02164084_58(i)->mapNameNoLevel_;
            levelLabel->pText_20_ = gTreasureMapScreen_ov004_02171010.pScreen_0_->inline_ov004_02164084_58(i)->mapLevelString_;
        }
        var20->flags_c_ &= ~8;
        SetMenuGridCell_ov023_021f9b30(grid, (unsigned short)(i + 0x50), i, 2);
        GameState* gameState = GameState::GetInstance();
        nameLabel->inline_ov004_02164084_47(0xf);
        levelLabel->inline_ov004_02164084_47(0xf);
        if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].discoveryState_ == 1) {
            var20->inline_ov004_02164084_47(0xf);
            var20->pText_20_ = data_ov004_02170e2c;
        } else if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].discoveryState_ == 2) {
            var20->inline_ov004_02164084_47(0xd);
            var20->pText_20_ = data_ov004_02170e33;
        } else if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].discoveryState_ == 3) {
            var20->inline_ov004_02164084_47(7);
            var20->pText_20_ = data_ov004_02170e3a;
        }
        if (GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, 0)) {
            if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].discoveryState_ == 1) {
                nameLabel->inline_ov004_02164084_47(4);
                levelLabel->inline_ov004_02164084_47(4);
                var20->inline_ov004_02164084_47(4);
            } else if (gTreasureMapScreen_ov004_02171010.pScreen_0_->pageMapDetails_ad4_[i].discoveryState_ == 2) {
                nameLabel->inline_ov004_02164084_47(4);
                levelLabel->inline_ov004_02164084_47(4);
                var20->inline_ov004_02164084_47(4);
            }
        } else {
            if (!GetTreasureMapRequest_02011930(gameState, 0, 0, 0)) continue;
            if (!gTreasureMapScreen_ov004_02171010.pScreen_0_->maps_0_[mapIndex].GetInitialByteUnknownBit()) continue;
            nameLabel->inline_ov004_02164084_47(4);
            levelLabel->inline_ov004_02164084_47(4);
            var20->inline_ov004_02164084_47(4);
        }
#else
        if (mapDetails->mapType_ == 1) {
            nameLabel->pText_20_ = mapDetails->regular_.nameNoLevel_;
            levelLabel->pText_20_ = mapDetails->regular_.levelString_;
        } else if (mapDetails->mapType_ == 2) {
            nameLabel->pText_20_ = mapDetails->legacy_.mapNameNoLevel_;
            levelLabel->pText_20_ = mapDetails->legacy_.mapLevelString_;
        }
        GameState* gameState = GameState::GetInstance();
        nameLabel->inline_ov004_02164084_47(0xf);
        levelLabel->inline_ov004_02164084_47(0xf);
        if (mapDetails->discoveryState_ == 1) {
            func_ov023_021f6600(menu, i + 0x230, 8);
        } else if (mapDetails->discoveryState_ == 2) {
            func_ov023_021f6600(menu, i + 0x226, 8);
        } else if (mapDetails->discoveryState_ == 3) {
            func_ov023_021f6600(menu, i + 0x23a, 8);
        }
        if (GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, 0)) {
            if (mapDetails->discoveryState_ == 1) {
                nameLabel->inline_ov004_02164084_47(4);
                levelLabel->inline_ov004_02164084_47(4);
            } else if (mapDetails->discoveryState_ == 2) {
                nameLabel->inline_ov004_02164084_47(4);
                levelLabel->inline_ov004_02164084_47(4);
            }
        } else {
            if (!GetTreasureMapRequest_02011930(gameState, 0, 0, 0)) continue;
            if (!gTreasureMapScreen_ov004_02171010.pScreen_0_->maps_0_[mapIndex].GetInitialByteUnknownBit()) continue;
            nameLabel->inline_ov004_02164084_47(4);
            levelLabel->inline_ov004_02164084_47(4);
        }
#endif
    }
    allocator->Free(legacyStatsData);
    BackgroundLoader::RemoveLockGlobal();
    if (gTreasureMapScreen_ov004_02171010.pScreen_0_->mapCount_18f4_ == 0) {
        grid->page_5c_ = 1;
        grid->pageCount_5e_ = 1;
        SetMenuGridCell_ov023_021f9b30(grid, 0x3c, 0, 0);
#if defined(jpn)
        SetMenuGridCell_ov023_021f9b30(grid, 0x46, 0, 1);
        SetMenuGridCell_ov023_021f9b30(grid, 0x50, 0, 2);
#endif
        Struct_ov004_02164084* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x1f4);
        if (object) object->flags_c_ |= 8;
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x14);
        if (object) object->flags_c_ &= ~4;
        for (unsigned short i = 0; i < 0x10;) {
            object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), i + 0x3c);
            if (object) object->flags_c_ |= 8;
#if defined(jpn)
            object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), i + 0x46);
            if (object) object->flags_c_ |= 8;
            object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), i + 0x50);
            if (object) object->flags_c_ |= 8;
#endif
            i++;
        }
        object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x36);
        if (object) object->flags_c_ &= ~8;
        object = FindMenuObjectById_ov023_021f6880(objectList, 0x16);
        if (!object) return 0;
        if (func_ov023_021f6f10(object) != 6) return 0;
        object->flags_c_ |= 8;
    } else {
        Struct_ov004_02164084* emptyListObject = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x36);
        if (emptyListObject) emptyListObject->flags_c_ |= 8;
    }
    MoveMenuGridCursorToFilledCell_ov023_021f9d14(grid, menu);
    Struct_ov004_02164084* listWindow = FindMenuObjectById_ov023_021f6880(objectList, 0x14);
    if (!listWindow) return 0;
    if (func_ov023_021f6f10(listWindow) != 6) return 0;
    if (gTreasureMapScreen_ov004_02171010.pScreen_0_->mapCount_18f4_ <= 8) listWindow->flags_c_ &= ~4;
    else listWindow->flags_c_ |= 4;
    short windowPage = gTreasureMapScreen_ov004_02171010.pScreen_0_->page_18f6_;
    short windowPageCount = gTreasureMapScreen_ov004_02171010.pScreen_0_->pageCount_18f8_;
    listWindow->page_104_ = windowPage;
    listWindow->pageCount_106_ = windowPageCount;
    RedrawMenuWindow_ov023_021f809c(listWindow, menu);
    grid->isConfirmSoundEnabled_61_ = 1;
    return 0;
}
