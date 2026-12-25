#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_02198e30_17478 = 0x4196 };
#else
enum { Enum_ov017_02198e30_17478 = 0x4446 };
#endif
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_ov017_02198e30 {
    unsigned short areaId_0_;
    short angle_2_;
    char pivot_4_[0x10 - 4];
    unsigned int maxDistanceSq_10_;
    char box_14_[0x2c - 0x14];
    struct Struct_ov017_02198e30* pNext_2c_;
};

struct Struct_ov017_02198e30_2 {
    char unknown_0_[0x491];
    signed char currentAreaId_491_;
    char unknown_492_[0x494 - 0x492];
    struct Struct_ov017_02198e30* pTriggerAreas_494_;
};

struct Struct_ov017_02198e30_3 {
    char unknown_0_[4];
    int areaId_4_;
    char unknown_8_[0x30 - 8];
    int pDeferredActions_30_;
};

extern "C" struct Struct_ov017_02198e30_2* func_0205ec34(void);
extern "C" int IsPointInRotatedBoundingBox_020321e0(Vector3fix* point, void* box, int angle, void* pivot, unsigned int maxDistanceSq);
extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);

// USA: UpdateCurrentTriggerArea_ov017_02198e30
extern "C" ARM void UpdateCurrentTriggerArea_ov017_02198e30(unsigned char* gameResources) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov017_02198e30_2* flagManager = func_0205ec34();
    struct Struct_ov017_02198e30* area = flagManager->pTriggerAreas_494_;
    GameObject* currentLeader = gameState->GetUnknownGameObject();

    for (; area != 0; area = area->pNext_2c_) {
        if (IsPointInRotatedBoundingBox_020321e0(&currentLeader->obj3D_.position_, area->box_14_, area->angle_2_, area->pivot_4_, area->maxDistanceSq_10_)) {
            break;
        }
    }

    signed char currentAreaId = flagManager->currentAreaId_491_;

    if (area == 0) {
        if (currentAreaId > -1) {
            struct Struct_ov017_02198e30_3 leaveTriggerResult;
            leaveTriggerResult.areaId_4_ = currentAreaId;
            if (RunTrigger_020649b0(flagManager, 5, &leaveTriggerResult)) {
                RunDeferredTriggerActions_0206f81c(&leaveTriggerResult);
            }
            flagManager->currentAreaId_491_ = -1;
        }
        return;
    }

    if (area->areaId_0_ == currentAreaId) return;

    struct Struct_ov017_02198e30_3 triggerResult;
    if (currentAreaId > -1) {
        triggerResult.areaId_4_ = currentAreaId;
        if (RunTrigger_020649b0(flagManager, 5, &triggerResult)) {
            RunDeferredTriggerActions_0206f81c(&triggerResult);
        }
        triggerResult.areaId_4_ = -1;
        triggerResult.pDeferredActions_30_ = 0;
    }

    gameResources[Enum_ov017_02198e30_17478] = area->areaId_0_;
    triggerResult.areaId_4_ = area->areaId_0_;
    if (RunTrigger_020649b0(flagManager, 2, &triggerResult)) {
        RunDeferredTriggerActions_0206f81c(&triggerResult);
    }

    unsigned short enteredAreaId = area->areaId_0_;
    func_0205ec34()->currentAreaId_491_ = enteredAreaId;
}
