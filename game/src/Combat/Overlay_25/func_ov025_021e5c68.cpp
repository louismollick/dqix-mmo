#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov025_021e5c68 {
    char unknown_0_[0x70];
    Vector3fix orbit_70_;
};

struct Struct_ov025_021e5c68_2 {
    char unknown_0_[8];
    Vector3fix orbit_8_;
    unsigned char mode_14_;
};

struct Struct_ov025_021e5c68_3 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
};

extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);
struct BattleAction_ov000_0215440c;
extern "C" Struct_ov025_021e5c68_3* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" char* GetBattleScene_ov000_02160130();

// USA: RunBACTSetCameraOrbitCommand_ov025_021e5c68
extern "C" ARM int RunBACTSetCameraOrbitCommand_ov025_021e5c68(Struct_ov025_021e5c68_2* command, void* action) {
#if defined(jpn)
 enum {Enum_ov025_021e5c68_28629=0x71c5};
#else
 enum {Enum_ov025_021e5c68_28629=0x6fd5};
#endif
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021e5c68* camera = (Struct_ov025_021e5c68*)func_020100bc(gameState);
    if (command->mode_14_ == 0) {
        if (camera != 0) SetCameraOrbitFromArray_0202e694(camera, (int*)&command->orbit_8_);
    } else if (command->mode_14_ == 2) {
        fix32_t targetHeight = 1;
        Struct_ov025_021e5c68_3* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
        if (target != 0) {
            GameObject* combatant = gameState->GetCombatantByIndex(target->combatantIndex_e_);
            if (combatant != 0) targetHeight = combatant->obj3D_.GetHeight();
        }
        float heightScale = 1.0f;
        if (targetHeight >= 0x24cc) {
            heightScale = 1.0f + ((targetHeight / 4096.0f - 2.3f) * 0.6f) / 1.7f;
            if (heightScale >= 1.6f) heightScale = 1.6f;
        }
        command->orbit_8_.z = (int)(4096.0f * ((command->orbit_8_.z / 4096.0f) * heightScale));
        if (camera != 0) SetCameraOrbitFromArray_0202e694(camera, (int*)&command->orbit_8_);
    } else {
        if (camera != 0) {
            Vector3fix orbit = camera->orbit_70_;
            Vector3fix offset = command->orbit_8_;
            orbit.x = orbit.x + offset.x;
            orbit.y = orbit.y + offset.y;
            orbit.z = orbit.z + offset.z;
            SetCameraOrbitFromArray_0202e694(camera, (int*)&orbit);
        }
    }
    char* battleScene = GetBattleScene_ov000_02160130();
    if (battleScene != 0) battleScene[Enum_ov025_021e5c68_28629] = 1;
    return 1;
}
