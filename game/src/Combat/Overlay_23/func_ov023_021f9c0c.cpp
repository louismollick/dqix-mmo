#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov004_021698f4 { char unknown_0_[0x20]; void* pCells_20_; unsigned short rowCount_24_; unsigned short columnCount_26_; };

// USA: ClearMenuGridCells_ov023_021f9c0c
extern "C" ARM void* ClearMenuGridCells_ov023_021f9c0c(struct Struct_ov004_021698f4* grid) {
    unsigned short rowCount = grid->rowCount_24_;
    unsigned short columnCount = grid->columnCount_26_;
    void* cells = grid->pCells_20_;
    return memset(cells, 0, columnCount * (rowCount * 2));
}
