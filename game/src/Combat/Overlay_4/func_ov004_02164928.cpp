#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/DetailedTreasureMapData.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "std_library_functions.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov004_02164928 {
    TreasureMapMetadata maps_0_[99];
    DetailedTreasureMapData pageMapDetails_ad4_[8];
    unsigned char mapCount_18f4_;
};
struct Struct_ov004_02164928_2 { int unknown_0_, unknown_4_, unknown_8_; };
struct Struct_0201165c { Struct_ov004_02164928_2 unknown_0_; unsigned int unknown_c_, unknown_10_; };
struct MenuGrid_ov004_021549e4_2;
struct Struct_020d8080;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern Struct_ov004_02164928* gTreasureMapScreen_ov004_02171010;
extern "C" GameResources* GetResources_0200fb8c(int*);
extern "C" Zone3D* GetZone3D_02012fe4();
int IsBrightnessTransitionActive(GameResources*);
extern "C" int GetSelectedTreasureMapIndex_ov004_021634dc(void*);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" MenuGrid_ov004_021549e4_2* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(MenuGrid_ov004_021549e4_2*);
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(MenuGrid_ov004_021549e4_2*);
extern "C" void func_0201165c(char*, const void*, int, Struct_0201165c);
typedef void (*Type_ov004_02164928)(char*, const void*, int, Struct_ov004_02164928_2, unsigned int, unsigned int);
extern "C" unsigned char func_02090294(ActiveGrottoClass*);
extern "C" void ShowGrottoEntrance_0208f748(char*, int*);
extern "C" void func_ov017_021cfcec(unsigned char);
extern "C" void func_02011408(void*);
extern "C" int* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsNotLocalWirelessGuest_0202c508(int*);
extern "C" void SendGuestGrottoExit_ov017_021cfabc();
extern "C" void SendGrottoInfo_ov017_021cf730(int, int);
extern "C" void func_ov017_021d3ec8();
extern "C" void ResetTreasureMapTask_020d8080(Struct_020d8080*);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);

// JPN: 0x02164fe8; USA/EUR: 0x02164928.
extern "C" ARM int SetOutForTreasureMap_ov004_02164928(void* menu) {
    if (gTreasureMapScreen_ov004_02171010->mapCount_18f4_ == 0) return 0;
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetResources_0200fb8c(((int*)(gameState)));
    Zone3D* zone3D = GetZone3D_02012fe4();
    ActiveGrottoClass* zoneGrotto = (&zone3D->grotto_);
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    if (IsBrightnessTransitionActive(gameResources)) return 0;
    for (int i = 0; i < gTreasureMapScreen_ov004_02171010->mapCount_18f4_; ++i)
        gTreasureMapScreen_ov004_02171010->maps_0_[i].ClearInitialByteUnknownBit();
    int selectedMapIndex = GetSelectedTreasureMapIndex_ov004_021634dc(menu);
    for (int j = 0; j < 99; ++j)
        gTreasureMapScreen_ov004_02171010->maps_0_[j].ClearInitialByteUnknownBit();
    gTreasureMapScreen_ov004_02171010->maps_0_[selectedMapIndex].SetInitialByteUnknownBit();
    MenuGrid_ov004_021549e4_2* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 10);
    if (!grid) return 0;
    if (func_ov023_021f6f10(grid) != 7) return 0;
    unsigned int selectedRow = GetMenuGridCursorRow_ov023_021f9bb0(grid);
#if defined(jpn)
    if (gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].mapType_ == 1) {
        ((Type_ov004_02164928)(func_0201165c))(((char*)(gameState)), &gTreasureMapScreen_ov004_02171010->maps_0_[selectedMapIndex], gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].entranceZoneID_, *((Struct_ov004_02164928_2*)(&gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].entranceX_)), gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].regular_.environ_, gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].regular_.startingMonsterRank_);
        grotto->unknown_8 = func_02090294(zoneGrotto);
    } else if (gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].mapType_ == 2) {
        ((Type_ov004_02164928)(func_0201165c))(((char*)(gameState)), &gTreasureMapScreen_ov004_02171010->maps_0_[selectedMapIndex], gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].entranceZoneID_, *((Struct_ov004_02164928_2*)(&gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].entranceX_)), 0, 0);
        grotto->unknown_8 = func_02090294(zoneGrotto);
    }
    strcpy(grotto->activeMapImageName, gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].mapImageName_);
    if (gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].mapType_ == 1) {
        DetailedTreasureMapData::RegularMapData* var10 = &gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].regular_;
        sprintf(grotto->activeMapNameNoLevel, var10->nameNoLevel_);
        grotto->activeMapLevel = gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].regular_.level_;
    } else if (gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].mapType_ == 2) {
        DetailedTreasureMapData::LegacyBossMapData* var11 = &gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].legacy_;
        sprintf(grotto->activeMapNameNoLevel, var11->mapNameNoLevel_);
        grotto->activeMapLevel = gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].legacy_.level_;
    }
#else
    Struct_ov004_02164928* screen = gTreasureMapScreen_ov004_02171010;
    DetailedTreasureMapData* mapDetails = &screen->pageMapDetails_ad4_[selectedRow];
    if (mapDetails->mapType_ == 1) {
        ((Type_ov004_02164928)(func_0201165c))(((char*)(gameState)), &screen->maps_0_[selectedMapIndex], mapDetails->entranceZoneID_, *((Struct_ov004_02164928_2*)(&mapDetails->entranceX_)), mapDetails->regular_.environ_, mapDetails->regular_.startingMonsterRank_);
        grotto->unknown_8 = func_02090294(zoneGrotto);
    } else if (mapDetails->mapType_ == 2) {
        ((Type_ov004_02164928)(func_0201165c))(((char*)(gameState)), &screen->maps_0_[selectedMapIndex], mapDetails->entranceZoneID_, *((Struct_ov004_02164928_2*)(&mapDetails->entranceX_)), 0, 0);
        grotto->unknown_8 = func_02090294(zoneGrotto);
    }
    strcpy(grotto->activeMapImageName, mapDetails->mapImageName_);
    if (mapDetails->mapType_ == 1) {
        DetailedTreasureMapData::RegularMapData* regularMap = &mapDetails->regular_;
        sprintf(grotto->activeMapNameNoLevel, regularMap->nameNoLevel_);
        grotto->activeMapLevel = mapDetails->regular_.level_;
        *((unsigned short*)(grotto->unk_a)) = mapDetails->regular_.suffix_;
    } else if (mapDetails->mapType_ == 2) {
        DetailedTreasureMapData::LegacyBossMapData* legacyMap = &mapDetails->legacy_;
        sprintf(grotto->activeMapNameNoLevel, legacyMap->mapNameNoLevel_);
        grotto->activeMapLevel = mapDetails->legacy_.level_;
        *((unsigned short*)(grotto->unk_a)) = 0;
    }
#endif
    GrottoStruct* grottoForEntrance = gameState->GetGrottoStruct();
    char* grottoEntrance = zone3D->unk_2664;
    if (grottoForEntrance->unknown_0[0]) {
        if (grottoForEntrance->activeMapData.GetDiscoveryState() == DiscoveryState_Discovered ||
            grottoForEntrance->activeMapData.GetDiscoveryState() == DiscoveryState_Cleared) {
            ShowGrottoEntrance_0208f748(grottoEntrance, &grottoForEntrance->entranceX);
        }
    }
    grottoForEntrance->unknown_0[3] = 0;
    func_ov017_021cfcec(1);
    func_02011408(gameState);
    int* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8(wireless) && IsNotLocalWirelessGuest_0202c508(wireless)) {
        SendGuestGrottoExit_ov017_021cfabc();
        SendGrottoInfo_ov017_021cf730(-1, 0);
        func_ov017_021d3ec8();
    }
#if defined(jpn)
    if (gTreasureMapScreen_ov004_02171010->pageMapDetails_ad4_[selectedRow].discoveryState_ == 1) {
#else
    if (mapDetails->discoveryState_ == 1) {
#endif
        Queue_0201bdac_2* queue;
        Struct_020d8080* node = static_cast<Struct_020d8080*>(gameResources->unknown_ptr_array_3afc[42]);
        queue = static_cast<Queue_0201bdac_2*>(gameResources->unknown_ptr_array_36fc[0]);
        ResetTreasureMapTask_020d8080(node);
        AppendToQueue_020469b4(queue, ((QueueNode_0201bdac*)(node)));
    }
    return 0;
}
