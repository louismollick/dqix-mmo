#include <globaldefs.h>

extern "C" void* func_ov023_021f6524(void* arg0, int arg1);
struct MenuGrid_ov004_021549e4_4;
extern "C" unsigned short GetMenuGridCursorColumn_ov023_021f9bc0(struct MenuGrid_ov004_021549e4_4* grid);
struct MenuGrid_ov004_021549e4_2;
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
struct MenuGrid_ov004_021549e4_3;
extern "C" unsigned int GetMenuGridCell_ov023_021f9b6c(struct MenuGrid_ov004_021549e4_3* grid, unsigned int row, unsigned int column);

// USA: GetMenuGridCursorCell_ov023_021f6558
extern "C" ARM void* GetMenuGridCursorCell_ov023_021f6558(void* menu, int gridId) {
    void* grid = func_ov023_021f6524(menu, gridId);
    if (grid == 0) return (void*)-1;
    unsigned int cursorColumn = GetMenuGridCursorColumn_ov023_021f9bc0((struct MenuGrid_ov004_021549e4_4*)grid);
    unsigned int cursorRow = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)grid);
    return (void*)GetMenuGridCell_ov023_021f9b6c((struct MenuGrid_ov004_021549e4_3*)grid, cursorRow, cursorColumn);
}
