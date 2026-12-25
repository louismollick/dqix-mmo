#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e5a2c_24576 = 0x7000, Enum_ov025_021e5a2c_4053 = 0x1c5 };
#else
enum { Enum_ov025_021e5a2c_24576 = 0x6000, Enum_ov025_021e5a2c_4053 = 0xfd5 };
#endif

#include "GameState/GameState.h"
#include "GameState/Field3b0.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov025_021e5a2c {
    char unknown_0_[Enum_ov025_021e5a2c_24576 + Enum_ov025_021e5a2c_4053];
    unsigned char unknown_6fd5_;
};
struct Struct_ov001_02158ae4_3 {
    int unknown_0_;
    Vector3i unknown_4_;
};
struct Struct_ov025_021e5a2c_2 {
    char unknown_0_[8];
    Vector3i eye_8_;
};
extern "C" Struct_ov025_021e5a2c* GetBattleScene_ov000_02160130(void);

// USA: RunBACTSetCameraEyeCommand_ov025_021e5a2c
extern "C" ARM int RunBACTSetCameraEyeCommand_ov025_021e5a2c(Struct_ov025_021e5a2c_2* command) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov001_02158ae4_3* camera = (Struct_ov001_02158ae4_3*)func_020100bc(gameState);
    if (camera != 0) {
        camera->unknown_4_ = command->eye_8_;
    }
    Struct_ov025_021e5a2c* battleScene = GetBattleScene_ov000_02160130();
    if (battleScene) {
        battleScene->unknown_6fd5_ = 1;
    }
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
