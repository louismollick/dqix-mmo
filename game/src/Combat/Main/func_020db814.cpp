#include <globaldefs.h>
#include "Resource/GameResources.h"

struct GameResources;
void Stub(GameResources*);
void UpdateBrightnessTransitions(GameResources*);
void ApplyBrightness(GameResources*);

struct Struct_020db814 {
    char unknown_0_[0x28];
    unsigned char allowBrightnessApply_28_;
};

// USA: ForceUpdateAndApplyBrightness_020db814
extern "C" ARM void ForceUpdateAndApplyBrightness_020db814(void*) {
    struct Struct_020db814* gameResources = (struct Struct_020db814*)GetGameResources();
    if (gameResources == NULL) {
        return;
    }
    gameResources->allowBrightnessApply_28_ = 1;
    Stub((GameResources*)gameResources);
    UpdateBrightnessTransitions((GameResources*)gameResources);
    ApplyBrightness((GameResources*)gameResources);
}
