#include <globaldefs.h>

struct TriggerArea_02061c04_27 {
    char unknown_0_[0x2c];
    struct TriggerArea_02061c04_27* pNext_2c_;
};

struct FlagManager_02061c04_28 {
    char unknown_0_[0x494];
    struct TriggerArea_02061c04_27* pTriggerAreas_494_;
};

// USA: AppendTriggerArea_02064af8
extern "C" ARM void AppendTriggerArea_02064af8(struct FlagManager_02061c04_28* flagManager, struct TriggerArea_02061c04_27* area) {
    struct TriggerArea_02061c04_27* lastArea = flagManager->pTriggerAreas_494_;
    if (lastArea == 0) {
        flagManager->pTriggerAreas_494_ = area;
        return;
    }
    while (lastArea->pNext_2c_ != 0) {
        lastArea = lastArea->pNext_2c_;
    }
    lastArea->pNext_2c_ = area;
}
