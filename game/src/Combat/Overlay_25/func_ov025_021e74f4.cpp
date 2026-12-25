#include <globaldefs.h>
#include "Graphics/LightingManager.h"

struct Struct_ov025_021e74f4_2 {
    char unknown_0_[8];
    fix16_t targetBrightness_8_;
    unsigned short fadeLength_a_;
};
struct Struct_ov025_021e74f4 {
#if defined(jpn)
    char unknown_0_[0x71c4];
#else
    char unknown1_0_[0x6fd4];
#endif
    unsigned char unknown_6fd4_;
};
extern "C" Struct_ov025_021e74f4* GetBattleScene_ov000_02160130();

// USA: RunBACTBeginLightingFadeCommand_ov025_021e74f4
extern "C" ARM int RunBACTBeginLightingFadeCommand_ov025_021e74f4(Struct_ov025_021e74f4_2* command) {
    LightingManager::GetInstance()->BeginFade(command->targetBrightness_8_, command->fadeLength_a_);
    GetBattleScene_ov000_02160130()->unknown_6fd4_ = 1;
    return 1;
}
