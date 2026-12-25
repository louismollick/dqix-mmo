#include <globaldefs.h>

struct MenuGrid_ov004_021549e4_3 {
    char unknown_0_[0x20];
    unsigned short* pCells_20_;
    unsigned short rowCount_24_;
    unsigned short columnCount_26_;
};

// USA: GetMenuGridCell_ov023_021f9b6c
extern "C" ARM unsigned int GetMenuGridCell_ov023_021f9b6c(struct MenuGrid_ov004_021549e4_3* grid, unsigned int row, unsigned int column) {
    if (!grid->pCells_20_) return 0;
    if (grid->rowCount_24_ <= row || grid->columnCount_26_ <= column) return 0;
    return grid->pCells_20_[row * grid->columnCount_26_ + column];
}
