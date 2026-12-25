#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
enum { Enum_ov004_02164670_2292 = 0x9f4, Enum_ov004_02164670_2301 = 0x9fd, Enum_ov004_02164670_6144 = 0x1900 };
#else
enum { Enum_ov004_02164670_2292 = 0x8f4, Enum_ov004_02164670_2301 = 0x8fd, Enum_ov004_02164670_6144 = 0x1800 };
#endif

extern "C" void* GetMenuObjectList_ov011_021849c8(void);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
#if defined(jpn)
extern "C" unsigned int func_ov023_021f6f10(void* arg0);
#define NODE_KIND_CALL func_ov023_021f6f10
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#define NODE_KIND_CALL func_ov024_021f6f10
#endif
struct Struct_ov004_02164670;
extern char* gTreasureMapScreen_ov004_02171010;
struct Struct_ov004_0216351c;
extern "C" void GetMenuGridPage_ov004_0216351c(struct Struct_ov004_0216351c* grid, short* outPage, short* outPageCount);
extern "C" void RefreshTreasureMapList_ov004_02164084(void* menu);

// USA: SyncTreasureMapListPage_ov004_02164670
extern "C" ARM int SyncTreasureMapListPage_ov004_02164670(void* menu) {
    void* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(), 0xa);
    if (grid == NULL) return 0;
    int objectKind = NODE_KIND_CALL(grid);
    if (objectKind != 7) return 0;

    GameState::GetInstance();
    struct Struct_ov004_02164670* gameResources = ((struct Struct_ov004_02164670*)GetGameResources());
    if (*(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02164670_2292) == 0) goto fastpath;
    if (IsBrightnessZero((GameResources*)gameResources, false) == 0) goto fastpath;
    if (*(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02164670_2301) == 0) goto swappath;

fastpath: {
    char* screenPagingBase = gTreasureMapScreen_ov004_02171010 + Enum_ov004_02164670_6144;
    short pageCount = *(short*)(screenPagingBase + 0xf8);
    short page = *(short*)(screenPagingBase + 0xf6);
    *(short*)((char*)grid + 0x5c) = page;
    *(short*)((char*)grid + 0x5e) = pageCount;
    return 0;
}

swappath: {
    short* savedPage = (short*)(gTreasureMapScreen_ov004_02171010 + 0xf6 + Enum_ov004_02164670_6144);
    #if defined(jpn)
    short* savedPageCount = (short*)(gTreasureMapScreen_ov004_02171010 + 0x1f8 + 0x1800);
#else
    short* savedPageCount = (short*)(gTreasureMapScreen_ov004_02171010 + 0xf8 + Enum_ov004_02164670_6144);
#endif
    GetMenuGridPage_ov004_0216351c((struct Struct_ov004_0216351c*)grid, savedPage, savedPageCount);
    RefreshTreasureMapList_ov004_02164084(menu);
    return 0;
}
}
