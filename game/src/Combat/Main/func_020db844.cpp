#include <globaldefs.h>
#include "Resource/GameResources.h"

struct GameResources;
void SetMainBrightness(GameResources*, int, int);
void SetSubBrightness(GameResources*, int, int);

struct Struct_020db3f4_3 {
    unsigned char unknown_0_[0x6c];
    unsigned char isBrightnessTakeoverEnabled_6c_;
};

// USA: SetLoadingIndicatorBrightness_020db844
extern "C" ARM void SetLoadingIndicatorBrightness_020db844(struct Struct_020db3f4_3* indicator, int isSubScreen, int brightness, int duration) {
    int gameResources = (int)GetGameResources();
    if (gameResources == 0) return;
    indicator->isBrightnessTakeoverEnabled_6c_ = 0;
    if (isSubScreen == 0) SetMainBrightness((GameResources*)gameResources, brightness, duration);
    else SetSubBrightness((GameResources*)gameResources, brightness, duration);
    indicator->isBrightnessTakeoverEnabled_6c_ = 1;
}
