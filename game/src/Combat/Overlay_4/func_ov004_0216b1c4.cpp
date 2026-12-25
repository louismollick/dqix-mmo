#if defined(jpn)
#define R(j,u) (j)
#define func_ov024_021f6f10 func_ov023_021f6f10
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
#if defined(jpn)
#define func_ov024_021f6f10 func_ov023_021f6f10
extern "C" int func_ov024_021f6f10(void* arg0);
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#endif
struct Menu_ov004_02158dcc;
extern "C" void SetActiveMenuGrid_ov011_021849e0(struct Menu_ov004_02158dcc* menu, unsigned short gridId);
struct Struct_ov004_021698f4;
extern "C" void* ClearMenuGridCells_ov023_021f9c0c(struct Struct_ov004_021698f4* grid);

// USA: SetActiveMenuGridAndClearCells_ov004_0216b1c4
extern "C" ARM void* SetActiveMenuGridAndClearCells_ov004_0216b1c4(void* menu, int gridId) {
    void* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), gridId);
    if (!grid) return grid;
    int type = func_ov024_021f6f10(grid);
    if (type != 7) return (void*)type;
    SetActiveMenuGrid_ov011_021849e0((struct Menu_ov004_02158dcc*)menu, (unsigned short)gridId);
    return ClearMenuGridCells_ov023_021f9c0c((struct Struct_ov004_021698f4*)grid);
}
