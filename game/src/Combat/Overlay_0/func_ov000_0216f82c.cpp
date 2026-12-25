#include <globaldefs.h>
#include <std_library_functions.h>

extern "C" ARM void GetAdjacentCells_ov000_0216f82c(unsigned char* outAdjacentCells, const int* cell)
{
    int column = *cell % 9;
    int row = *cell / 9;
    unsigned char adjacentCells[6];
    if (row % 2 == 0) {
        if (column == 0) {
            if (row == 0) {
                adjacentCells[0] = 255;
                adjacentCells[1] = column + (row + 1) * 9;
                adjacentCells[2] = 255;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = 255;
                adjacentCells[5] = 255;
            } else if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = 255;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = 255;
                adjacentCells[5] = column + (row - 1) * 9;
            } else {
                adjacentCells[0] = 255;
                adjacentCells[1] = column + (row + 1) * 9;
                adjacentCells[2] = 255;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = 255;
                adjacentCells[5] = column + (row - 1) * 9;
            }
        } else if (column == 8) {
            if (row == 0) {
                adjacentCells[0] = column - 1 + (row + 1) * 9;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = 255;
                adjacentCells[4] = 255;
                adjacentCells[5] = 255;
            } else if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = 255;
                adjacentCells[4] = column - 1 + (row - 1) * 9;
                adjacentCells[5] = 255;
            } else {
                adjacentCells[0] = column - 1 + (row + 1) * 9;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = 255;
                adjacentCells[4] = column - 1 + (row - 1) * 9;
                adjacentCells[5] = 255;
            }
        } else {
            if (row == 0) {
                adjacentCells[0] = column - 1 + (row + 1) * 9;
                adjacentCells[1] = column + (row + 1) * 9;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = 255;
                adjacentCells[5] = 255;
            } else if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column - 1 + (row - 1) * 9;
                adjacentCells[5] = column + (row - 1) * 9;
            } else {
                adjacentCells[0] = column - 1 + (row + 1) * 9;
                adjacentCells[1] = column + (row + 1) * 9;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column - 1 + (row - 1) * 9;
                adjacentCells[5] = column + (row - 1) * 9;
            }
        }
    } else {
        if (column == 0) {
            if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = 255;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            } else {
                adjacentCells[0] = column + (row + 1) * 9;
                adjacentCells[1] = column + 1 + (row + 1) * 9;
                adjacentCells[2] = 255;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            }
        } else if (column == 7) {
            if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = 255;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            } else {
                adjacentCells[0] = column + (row + 1) * 9;
                adjacentCells[1] = column + 1 + (row + 1) * 9;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = 255;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            }
        } else if (column < 7) {
            if (row == 8) {
                adjacentCells[0] = 255;
                adjacentCells[1] = 255;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            } else {
                adjacentCells[0] = column + (row + 1) * 9;
                adjacentCells[1] = column + 1 + (row + 1) * 9;
                adjacentCells[2] = column - 1 + row * 9;
                adjacentCells[3] = column + 1 + row * 9;
                adjacentCells[4] = column + (row - 1) * 9;
                adjacentCells[5] = column + 1 + (row - 1) * 9;
            }
        } else {
            adjacentCells[0] = 255;
            adjacentCells[1] = 255;
            adjacentCells[2] = 255;
            adjacentCells[3] = 255;
            adjacentCells[4] = 255;
            adjacentCells[5] = 255;
        }
    }
    INLINE_MEMCPY(outAdjacentCells, adjacentCells, sizeof(adjacentCells));
}
