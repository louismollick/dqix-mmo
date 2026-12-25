#include <globaldefs.h>

struct MenuGrid_ov004_02153e20 {
    char unknown_0_[0x20];
    short* pCells_20_;
    unsigned short rowCount_24_;
    unsigned short columnCount_26_;
};

// USA: SetMenuGridCell_ov023_021f9b30
extern "C" ARM int SetMenuGridCell_ov023_021f9b30(struct MenuGrid_ov004_02153e20* grid, short objectId, unsigned int row, unsigned int column) {
    if (grid->pCells_20_ == NULL) {
        return 0;
    }
    if (!(grid->rowCount_24_ > row && grid->columnCount_26_ > column)) {
        return 0;
    }
    grid->pCells_20_[row * grid->columnCount_26_ + column] = objectId;
    return 1;
}
