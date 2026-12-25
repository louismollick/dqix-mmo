#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02000c9c_80 { unsigned int unknown_0_[4]; };

struct Struct_ov025_021eedb0 {
    unsigned int motionType_0_;
    unsigned int delayMs_4_;
    struct Struct_02000c9c_80 unknown_8_;
    struct Struct_ov025_021eedb0* pNext_18_;
};

struct Struct_ov025_021eedb0_2 {
    char unknown_0_[0xe0];
    struct Struct_ov025_021eedb0* pActiveMotions_e0_;
    struct Struct_ov025_021eedb0* pFreeMotions_e4_;
};

typedef int (*Type_02000c9c_4)(struct Struct_ov025_021eedb0*);
extern Type_02000c9c_4 gCombatantMotionHandlers_ov025_021ef93c[];

// USA: UpdateCombatantMotions_ov025_021eedb0
extern "C" ARM void UpdateCombatantMotions_ov025_021eedb0(struct Struct_ov025_021eedb0_2* queue) {
    GameState* gameState = GameState::GetInstance();
    unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
    struct Struct_ov025_021eedb0* motion = queue->pActiveMotions_e0_;
    struct Struct_ov025_021eedb0* prevMotion = 0;
    while (motion != 0) {
        if (deltaTime < motion->delayMs_4_) {
            motion->delayMs_4_ -= deltaTime;
        } else {
            motion->delayMs_4_ = 0;
            if (gCombatantMotionHandlers_ov025_021ef93c[motion->motionType_0_](motion) != 0) {
                if (prevMotion != 0) prevMotion->pNext_18_ = motion->pNext_18_;
                else queue->pActiveMotions_e0_ = motion->pNext_18_;
                struct Struct_ov025_021eedb0* nextMotion = motion->pNext_18_;
                motion->pNext_18_ = queue->pFreeMotions_e4_;
                queue->pFreeMotions_e4_ = motion;
                motion = nextMotion;
                continue;
            }
        }
        prevMotion = motion;
        motion = motion->pNext_18_;
    }
}
