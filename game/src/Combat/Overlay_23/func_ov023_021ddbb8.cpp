#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
void SetSubBrightness(GameResources*, int, int);
void SetMainBrightness(GameResources*, int, int);

// USA: SetItemInfoPanelBrightness_ov023_021ddbb8
extern "C" ARM void SetItemInfoPanelBrightness_ov023_021ddbb8(void* panel, int brightness, int duration) {
    int gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
    signed char isSubScreen = *(signed char*)((char*)panel
        + 0x77c
);
    if (isSubScreen == 1) {
        SetSubBrightness((GameResources*)gameResources, brightness, duration);
        return;
    }
    SetMainBrightness((GameResources*)gameResources, brightness, duration);
}
