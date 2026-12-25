#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
int IsSubBrightnessTransitionActive(GameResources*);
int IsMainBrightnessTransitionActive(GameResources*);

struct Struct_ov023_021dd59c { char unknown_0_[
#if defined(jpn)
0x6f8
#else
0x77c
#endif
]; signed char isSubScreen_77c_; };

// USA: IsItemInfoPanelBrightnessTransitionActive_ov023_021ddbf8
extern "C" ARM int IsItemInfoPanelBrightnessTransitionActive_ov023_021ddbf8(Struct_ov023_021dd59c* panel) {
    int* gameResources = (int*)GetResources_0200fb8c((int*)GameState::GetInstance());
    int isActive;
    if (panel->isSubScreen_77c_ == 1) {
        isActive = IsSubBrightnessTransitionActive((GameResources*)gameResources);
    } else {
        isActive = IsMainBrightnessTransitionActive((GameResources*)gameResources);
    }
    return isActive != 0;
}
