#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

#if defined(jpn)
enum { Enum_ov025_021e5a6c_28629 = 0x71c5 };
#else
enum { Enum_ov025_021e5a6c_28629 = 0x6fd5 };
#endif

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

struct Struct_ov025_021e5a6c {
    char unknown_0_[8];
    Struct_ov009_0218aa28 target_8_;
    unsigned char mode_14_;
};

struct BattleAction_ov000_0215440c;
struct ActionTarget_ov000_021600f8;

extern "C" struct ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(struct BattleAction_ov000_0215440c* action, int index);
struct Vector3i;
extern "C" void* GetBattleScene_ov000_02160130(void);

// USA: RunBACTSetCameraTargetCommand_ov025_021e5a6c
extern "C" ARM int RunBACTSetCameraTargetCommand_ov025_021e5a6c(struct Struct_ov025_021e5a6c* command, struct BattleAction_ov000_0215440c* action) {
    GameState* gameState = GameState::GetInstance();
    void* camera = func_020100bc(gameState);
    unsigned char mode = command->mode_14_;
    if (mode == 0) {
        if (camera != 0) {
            *(Vector3i*)((int*)((char*)camera + 0x10)) = *(Vector3i const*)((int*)&command->target_8_);
        }
    } else if (mode == 2) {
        int targetHeight = 1;
        struct ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8(action, 0);
        if (target != 0) {
            GameObject* combatant = gameState->GetCombatantByIndex(*(short*)((char*)target + 0xe));
            if (combatant != 0) {
                targetHeight = combatant->obj3D_.GetHeight();
            }
        }
        float heightScale = 1.0f;
        if (targetHeight >= 9420) {
            heightScale = 1.0f + 0.6f * ((float)targetHeight / 4096.0f - 2.3f) / 1.7f;
            if (heightScale >= 1.6f) {
                heightScale = 1.6f;
            }
        }
        float y = (float)command->target_8_.unknown_4_ / 4096.0f;
        float z = (float)command->target_8_.unknown_8_ / 4096.0f;
        y = y * heightScale;
        z = z * heightScale;
        command->target_8_.unknown_4_ = (int)(4096.0f * y);
        command->target_8_.unknown_8_ = (int)(4096.0f * z);
        if (camera != 0) {
            *(Vector3i*)((int*)((char*)camera + 0x10)) = *(Vector3i const*)((int*)&command->target_8_);
        }
    } else {
        if (camera != 0) {
            Struct_ov009_0218aa28 cameraTarget = *(Struct_ov009_0218aa28*)((char*)camera + 0x10);
            Struct_ov009_0218aa28 offset = command->target_8_;
            cameraTarget.unknown_0_ = cameraTarget.unknown_0_ + offset.unknown_0_;
            cameraTarget.unknown_4_ = cameraTarget.unknown_4_ + offset.unknown_4_;
            cameraTarget.unknown_8_ = cameraTarget.unknown_8_ + offset.unknown_8_;
            *(Vector3i*)((int*)((char*)camera + 0x10)) = *(Vector3i const*)((int*)&cameraTarget);
        }
    }
    void* battleScene = GetBattleScene_ov000_02160130();
    if (battleScene != 0) {
        *(unsigned char*)((char*)battleScene + Enum_ov025_021e5a6c_28629) = 1;
    }
    return 1;
}
