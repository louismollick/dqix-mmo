#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
int SetSubBrightness(GameResources*, int, int);
int SetMainBrightness(GameResources*, int, int);

// USA: SetItemInfoPanelBrightness_ov023_021ddbb8
extern "C" ARM int SetItemInfoPanelBrightness_ov023_021ddbb8(void* panel, int brightness, int duration) {
    int gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
    signed char isSubScreen = *(signed char*)((char*)panel
#if defined(jpn)
        + 0x6f8
#else
        + 0x77c
#endif
);
    if (isSubScreen == 1) {
        return SetSubBrightness((GameResources*)gameResources, brightness, duration);
    }
    return SetMainBrightness((GameResources*)gameResources, brightness, duration);
}
