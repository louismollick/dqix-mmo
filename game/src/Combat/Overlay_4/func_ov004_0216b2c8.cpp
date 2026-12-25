#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct MenuGrid_ov004_02153e20;

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" int SetMenuGridCell_ov023_021f9b30(struct MenuGrid_ov004_02153e20* grid, unsigned short objectId, unsigned int row, unsigned int column);

// USA: SetMenuGridFirstColumnCell_ov004_0216b2c8
extern "C" ARM void SetMenuGridFirstColumnCell_ov004_0216b2c8(void* menu, int gridId, int objectId, int row) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* grid = FindMenuObjectById_ov023_021f6880(objectList, gridId);
    void* object = FindMenuObjectById_ov023_021f6880(objectList, objectId);
    if (grid == NULL || object == NULL) {
        return;
    }
    if (func_ov023_021f6f10(grid) != 7) {
        return;
    }
    if (!SetMenuGridCell_ov023_021f9b30((struct MenuGrid_ov004_02153e20*)grid, objectId, (unsigned short)row, 0)) {
        return;
    }
}
