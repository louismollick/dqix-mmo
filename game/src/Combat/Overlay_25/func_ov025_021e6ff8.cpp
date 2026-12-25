#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct BattleAction_ov000_0215440c;
struct ActionTarget_ov000_021600f8 {
    char unknown_0_[0xe];
    short unknown_e_;
};

struct Struct_ov025_021e6ff8 {
    char unknown_0_[8];
    unsigned char componentMask_8_;
    char unknown_9_[3];
    fix32_t yaw_c_;
    fix32_t height_10_;
    fix32_t distance_14_;
    int initialSpeed_18_;
    int maxSpeed_1c_;
    int acceleration_20_;
    unsigned char mode_24_;
};

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" unsigned char GetRedirectStep_ov025_021dcc64(void* battleScene);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void StartCameraOrbitMotion_0202edf8(char* camera, int targetOrbit, int initialSpeed, int maxSpeed, int acceleration);

// USA: RunBACTMoveCameraOrbitCommand_ov025_021e6ff8
extern "C" ARM int RunBACTMoveCameraOrbitCommand_ov025_021e6ff8(Struct_ov025_021e6ff8* command, BattleAction_ov000_0215440c* action) {
#if defined(jpn)
 enum { Enum_ov025_021e6ff8_28629=0x71c5 };
#else
 enum { Enum_ov025_021e6ff8_28629=0x6fd5 };
#endif
    GameState* gameState = GameState::GetInstance();
    void* camera = func_020100bc(gameState);
    void* battleScene = GetBattleScene_ov000_02160130();
    if (battleScene != NULL) {
        *((unsigned char*)battleScene + Enum_ov025_021e6ff8_28629) = 1;
        if (GetRedirectStep_ov025_021dcc64(battleScene)) {
            return 1;
        }
    }
    Vector3fix orbit = *(Vector3fix*)((char*)camera + 0x70);
    if (command->componentMask_8_ & 1) {
        if (fix32SignedAngleDistance(orbit.x, command->yaw_c_) > 0) {
            fix32_t raisedGoalYaw = command->yaw_c_;
            while (raisedGoalYaw < orbit.x) {
                raisedGoalYaw += FIX_2PI;
            }
            orbit.x = raisedGoalYaw;
        } else {
            fix32_t loweredGoalYaw = command->yaw_c_;
            while (orbit.x < loweredGoalYaw) {
                loweredGoalYaw -= FIX_2PI;
            }
            orbit.x = loweredGoalYaw;
        }
    }
    if (command->componentMask_8_ & 2) {
        orbit.y = command->height_10_;
    }
    if (command->componentMask_8_ & 4) {
        orbit.z = command->distance_14_;
    }
    if (command->mode_24_ == 2) {
        int targetHeight = 1;
        ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8(action, 0);
        if (target != NULL) {
            GameObject* combatant = gameState->GetCombatantByIndex(target->unknown_e_);
            if (combatant != NULL) {
                targetHeight = combatant->obj3D_.GetHeight();
            }
        }
        float heightScale = 1.0f;
        if (targetHeight >= 0x1800) {
            heightScale = 1.0f + 0.8f * ((float)targetHeight / 4096.0f - 1.5f) / 2.5f;
            if (heightScale >= 1.8f) {
                heightScale = 1.8f;
            }
        }
        float height = (float)orbit.y / 4096.0f;
        float distance = (float)orbit.z / 4096.0f;
        height = height * heightScale;
        distance = distance * heightScale;
        orbit.y = (int)(4096.0f * height);
        orbit.z = (int)(4096.0f * distance);
    }
    StartCameraOrbitMotion_0202edf8((char*)camera, (int)&orbit, command->initialSpeed_18_, command->maxSpeed_1c_, command->acceleration_20_);
    return 1;
}
