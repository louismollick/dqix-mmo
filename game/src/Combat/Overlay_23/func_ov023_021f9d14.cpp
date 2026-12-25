#include <globaldefs.h>

struct Struct_ov023_021f9d14 {
    char unknown_0_[0x20];
    unsigned short* pCells_20_;
    unsigned short unknown_24_;
    unsigned short columnCount_26_;
    unsigned short cursorRow_28_;
    unsigned short cursorColumn_2a_;
};

struct MenuGrid_ov004_021549e4_5;
extern "C" void SetMenuGridCursorIndex_ov023_021f9bdc(struct MenuGrid_ov004_021549e4_5* grid, int index);
extern "C" int MoveMenuCursorToSelection_ov023_021f98e0(void* grid, void* menu);

// USA: MoveMenuGridCursorToFilledCell_ov023_021f9d14
extern "C" ARM int MoveMenuGridCursorToFilledCell_ov023_021f9d14(struct Struct_ov023_021f9d14* grid, void* menu) {
    int column = grid->cursorColumn_2a_;
    int row = grid->cursorRow_28_;
    int columnCount = grid->columnCount_26_;
    int index = row * columnCount + column;
    while (grid->pCells_20_[index] == 0) {
        if (column == 0) {
            if (row == 0) break;
            column = columnCount - 1;
            row--;
        } else if (column > 0) {
            column--;
        }
        index = row * columnCount + column;
    }
    index = row * columnCount + column;
    if (grid->pCells_20_[index] == 0) index = 0;
    SetMenuGridCursorIndex_ov023_021f9bdc((struct MenuGrid_ov004_021549e4_5*)grid, (unsigned short)index);
    return MoveMenuCursorToSelection_ov023_021f98e0(grid, menu);
}
