#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"

struct CellPosition_02048cf0 { int x_0_; int z_4_; };
extern "C" struct CellPosition_02048cf0 GetCellPosition_ov000_0216f74c(int* cell);

// USA: FindNearestCell_ov025_021e1540
extern "C" ARM unsigned char FindNearestCell_ov025_021e1540(int objectIndex) {
    GameObject* object = GameState::GetInstance()->GetGameObjectByIndex(objectIndex);
    int nearestCell = 0;
    if (object != NULL) {
        Vector3fix position = object->obj3D_.position_;
        position.y = 0;
        fix32_t nearestDistance = 0x400000;
        int i;
        for (i = 0; i < 0x51; i++) {
            if (i % 18 == 17) {
                continue;
            }
            CellPosition_02048cf0 cellPosition = GetCellPosition_ov000_0216f74c(&i);
            Vector3fix cellVector = {0};
            cellVector.x = cellPosition.x_0_;
            cellVector.z = cellPosition.z_4_;
            fix32_t distance = Vector3fix_Distance(&position, &cellVector);
            if (distance < nearestDistance) {
                nearestCell = i;
                nearestDistance = distance;
            }
        }
    }
    return nearestCell;
}
