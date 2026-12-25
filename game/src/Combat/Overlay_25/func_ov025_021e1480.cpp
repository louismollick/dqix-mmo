#include <globaldefs.h>
#include "Combat/FormationPosition.h"

static inline int inline_02061c04_5(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

static inline CellPosition_02048cf0 inline_02048e2c_2(const int& arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int*>(&arg0));
}

// USA: FindNearestCellInList_ov025_021e1480
extern "C" ARM unsigned char FindNearestCellInList_ov025_021e1480(unsigned char cell, unsigned char* cells, int cellCount) {
    unsigned char nearestCell = 0;
    CellPosition_02048cf0 position = inline_02048e2c_2(cell);
    int nearestDistanceSquared = 0x400000;
    for (int i = 0; i < cellCount; i++) {
        CellPosition_02048cf0 cellPosition = inline_02048e2c_2(cells[i]);
        int distanceSquared = inline_02061c04_5(position.x_0_ - cellPosition.x_0_, position.x_0_ - cellPosition.x_0_) + inline_02061c04_5(position.z_4_ - cellPosition.z_4_, position.z_4_ - cellPosition.z_4_);
        if (distanceSquared < nearestDistanceSquared) {
            nearestCell = cells[i];
            nearestDistanceSquared = distanceSquared;
        }
    }
    return nearestCell;
}
