#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);
struct MenuGrid_ov004_021549e4_2;
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);

// USA: GetSelectedTreasureMapIndex_ov004_021634dc
extern "C" ARM int GetSelectedTreasureMapIndex_ov004_021634dc(void* menu) {
    void* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xa);
    if (!grid) return 0;
    if (func_ov023_021f6f10(grid) != 7) return 0;
    short page = *(short*)((char*)grid + 0x5c);
    return GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)grid) + (page << 3);
}
