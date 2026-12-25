#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct MenuGrid_ov004_021549e4_4;
struct MenuGrid_ov004_021549e4_2;
struct MenuGrid_ov004_021549e4_3;

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void**, int);
extern "C" unsigned short func_ov023_021f6f10(void*);
extern "C" unsigned short GetMenuGridCursorColumn_ov023_021f9bc0(MenuGrid_ov004_021549e4_4*);
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(MenuGrid_ov004_021549e4_2*);
extern "C" unsigned int GetMenuGridCell_ov023_021f9b6c(MenuGrid_ov004_021549e4_3*, unsigned int, unsigned int);

// USA: func_ov004_02156e68
extern "C" ARM void* func_ov004_02156e68(void* arg0, int arg1) {
    void* var0 = GetMenuObjectList_ov011_021849c8(arg0);
    void* var1 = FindMenuObjectById_ov023_021f6880((void**)var0, arg1);
    if (!var1) return 0;
    if (func_ov023_021f6f10(var1) != 7) return 0;
    unsigned short var2 = GetMenuGridCursorColumn_ov023_021f9bc0((MenuGrid_ov004_021549e4_4*)var1);
    unsigned int var3 = GetMenuGridCursorRow_ov023_021f9bb0((MenuGrid_ov004_021549e4_2*)var1);
    unsigned int var4 = GetMenuGridCell_ov023_021f9b6c((MenuGrid_ov004_021549e4_3*)var1, var3, var2);
    return FindMenuObjectById_ov023_021f6880((void**)var0, var4);
}
