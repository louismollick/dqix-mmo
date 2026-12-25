#include <globaldefs.h>
#include "Resource/Brightness.h"

struct GameResources;
void SetSubBrightness(GameResources*, int, int);
extern "C" int abs(int arg0);
extern "C" int _s32_div_f(int arg0, int arg1);

// USA: FadeOutSubScreen_02021428
extern "C" ARM void FadeOutSubScreen_02021428(void* subScreenDisplay, int duration) {
    GameResources* gameResources = GetGameResources();
    int brightness = GetBrightness(gameResources, true);
    if (brightness - 1 <= -16) {
        SetSubBrightness(gameResources, -16, 0);
        return;
    }
    if (brightness + 1 >= 0x10) {
        SetSubBrightness(gameResources, 0x10, 0);
        return;
    }
    if (brightness > 0) {
        if (brightness < 0) brightness = 0;
        if (brightness != 0) {
            duration = _s32_div_f(duration, abs(brightness));
        }
        SetSubBrightness(gameResources, 0x10, duration);
    } else {
        if (brightness > 0) brightness = 0;
        if (brightness != 0) {
            duration = _s32_div_f(duration, abs(brightness));
        }
        SetSubBrightness(gameResources, -16, duration);
    }
}
