#include <globaldefs.h>

struct Struct_ov025_021e120c {
    unsigned char adjacentCells_0_[6];
};

extern "C" void GetAdjacentCells_ov000_0216f82c(Struct_ov025_021e120c* outAdjacentCells, const int* cell);

static inline int inline_ov025_021e120c(unsigned char* arg0, unsigned int arg1) {
    return arg0[arg1] >= 0xf2 ? 1 : 0;
}

static inline void inline_ov025_021e120c_2(unsigned char* arg0, unsigned int arg1, unsigned char arg2) {
    if (arg1 < 0x51) {
        arg0[arg1] = arg2;
    }
}

// USA: MarkSurroundingCells_ov025_021e12f8
extern "C" ARM void MarkSurroundingCells_ov025_021e12f8(unsigned char* cellMap, int cell, unsigned char cellMark, unsigned char ringCount, unsigned char firstRing, unsigned char currentRing) {
    if (ringCount == currentRing) {
        return;
    }
    if (firstRing != 0) {
        firstRing--;
    }
    if (firstRing == 0) {
        currentRing++;
    }
    Struct_ov025_021e120c adjacentCells;
    Struct_ov025_021e120c outAdjacentCells;
    int centerCell;
    centerCell = cell;
    GetAdjacentCells_ov000_0216f82c(&outAdjacentCells, &centerCell);
    adjacentCells = outAdjacentCells;
    for (int i = 0; i < 6; i++) {
        unsigned char adjacentCell = adjacentCells.adjacentCells_0_[i];
        if (adjacentCell >= 0x51) {
            continue;
        }
        if (firstRing == 0 && inline_ov025_021e120c(cellMap, adjacentCell)) {
            continue;
        }
        if (currentRing < ringCount) {
            MarkSurroundingCells_ov025_021e12f8(cellMap, adjacentCell, cellMark, ringCount, firstRing, currentRing);
        }
        if (firstRing != 0) {
            continue;
        }
        inline_ov025_021e120c_2(cellMap, adjacentCell, cellMark);
    }
}
