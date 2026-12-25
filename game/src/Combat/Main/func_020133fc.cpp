#include <globaldefs.h>
#include "World/ZoneChest.h"

// USA: ResetChest_020133fc
extern "C" ARM void ResetChest_020133fc(Struct_020133fc* chest) {
    func_020130a8(&chest->position_0_, 0, 0, 0);
    chest->rotationY_c_ = 0;
    chest->lidAngle_e_ = 0;
    chest->stateTimer_10_ = 0;
    chest->state_16_ = 1;
    chest->chestType_17_ = 0;
    chest->index_1a_ = -1;
    chest->containerId_1c_ = 0;
    chest->openerObjectIndex_14_ = -1;
    chest->pSprite_20_ = NULL;
    chest->spriteRiseOffset_19_ = 0;
    chest->loadTaskId_12_ = -1;
    chest->isClosedAfterOpening_18_ = 0;
}
