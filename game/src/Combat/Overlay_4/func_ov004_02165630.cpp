#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/TreasureMapMetadata.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct MenuGrid_ov004_021549e4_2;
struct Struct_02011930;

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
int IsBrightnessTransitionActive(GameResources*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void func_ov004_02165a1c(void* arg0);
extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" unsigned char GetTreasureMapRequest_02011930(void* gameState, struct Struct_02011930* mapRequest, void* discoveredBy, void* clearedBy);
extern "C" int GetSelectedTreasureMapIndex_ov004_021634dc(void* menu);
extern "C" unsigned char GetCanvassMapAndChoosingFlag_020119f8(char* gameState, void* canvassMap);
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
extern "C" unsigned int GetMenuGridRowCount_ov023_021f9ba0(void* grid);
extern "C" int IsInGrotto_020117f0(GameState* arg0);

extern char* gTreasureMapScreen_ov004_02171010;

struct Struct_ov004_02165630 {
    char unknown_0_[0x5c];
    short page_5c_;
    short unknown_5e_;
    char unknown_60_;
    unsigned char isConfirmSoundEnabled_61_;
};

// USA: SelectTreasureMap_ov004_02165630
extern "C" ARM int SelectTreasureMap_ov004_02165630(void* menu) {
#if defined(jpn)
 enum { Enum_ov004_02165630_2292 = 0x9f4, Enum_ov004_02165630_452 = 0x1e4, Enum_ov004_02165630_2301 = 0x9fd };
#else
 enum { Enum_ov004_02165630_2292 = 0x8f4, Enum_ov004_02165630_452 = 0x1c4, Enum_ov004_02165630_2301 = 0x8fd };
#endif
    if (*(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02165630_2292) == 0) return 0;

    Struct_ov004_02165630* grid = (Struct_ov004_02165630*)FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xa);
    if (!grid || func_ov023_021f6f10(grid) != 7) return 0;

    GameState* gameState = GameState::GetInstance();
    if (IsBrightnessTransitionActive((GameResources*)((int*)GetResources_0200fb8c((int*)gameState))) != 0) {
        grid->isConfirmSoundEnabled_61_ = 0;
        return 0;
    }
    grid->isConfirmSoundEnabled_61_ = 1;

    Struct_ov004_02165630* cursorGrid = (Struct_ov004_02165630*)FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xa);
    if (!cursorGrid) return 0;
    if (func_ov023_021f6f10(cursorGrid) != 7) return 0;

    if (GetTreasureMapRequest_02011930(gameState, NULL, NULL, NULL) != 0) {
        int selectedMapIndex = GetSelectedTreasureMapIndex_ov004_021634dc(menu);
        if (((TreasureMapMetadata*)(gTreasureMapScreen_ov004_02171010 + selectedMapIndex * 0x1c))->GetInitialByteUnknownBit()) {
            grid->isConfirmSoundEnabled_61_ = 0;
            return 0;
        }
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x68);
    } else if (GetCanvassMapAndChoosingFlag_020119f8((char*)gameState, NULL) != 0) {
        unsigned int canvassedMapRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)cursorGrid);
        if (*(unsigned char*)(gTreasureMapScreen_ov004_02171010 + canvassedMapRow * Enum_ov004_02165630_452 + 0xad4) != 3) {
            grid->isConfirmSoundEnabled_61_ = 0;
        } else {
            func_ov004_02165a1c(menu);
        }
    } else {
        void* wireless = func_0202ae18();
        GetZone3D_02012fe4();
        if (IsLocalWirelessGuest_0202c540(wireless)) {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x6e);
        } else if (IsInGrotto_020117f0(gameState)) {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x76);
        } else {
            short page = cursorGrid->page_5c_;
            unsigned int cursorRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)cursorGrid);
            unsigned short mapIndex = page * GetMenuGridRowCount_ov023_021f9ba0(cursorGrid) + cursorRow;
            if (((TreasureMapMetadata*)(gTreasureMapScreen_ov004_02171010 + mapIndex * 0x1c))->GetInitialByteUnknownBit()) {
                QueueMenuScriptEntry_ov011_021848a0(menu, 0x74);
            } else {
                *(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02165630_2301) = 1;
                QueueMenuScriptEntry_ov011_021848a0(menu, 0x66);
            }
        }
    }
    return 0;
}
