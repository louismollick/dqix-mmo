#include "NitroSDK/ColorEffects.h"
#include <globaldefs.h>

struct Struct_ov002_02155f4c;
struct TextWindowManager_0205d2bc;
struct YesNoWindow_020e2834;
struct YesNoWindow_020e28dc;
struct DisplayWindow_020439b0;

extern "C" void func_ov023_021e76a8(Struct_ov002_02155f4c *arg0);
extern "C" void CopyAccoladeDisplayToVRAM_ov023_021eb4f4(char *display);
extern "C" void CopySkillPointAllocationWindowsToVRAM_ov013_02184aec(void *allocationWindows);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc *windowManager);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int *displayWindow, int layers, int isEffectEnabled);
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc *yesNoWindow);
extern "C" void SetDisplayWindowEnabled_020e2cc4(DisplayWindow_020439b0 *displayWindow, int isEnabled);
extern "C" void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(YesNoWindow_020e2834 *yesNoWindow);

struct Struct_ov002_02155f4c_3 {
    char unknown_0_[0x10];
    char *pWindow_10_;
};

struct Struct_ov002_02155f4c_2 {
    Struct_ov002_02155f4c_3 *yesNoWindows_0_[2];
};

#if defined(jpn)
#define REGIONAL_OFFSET(jp, us) (jp)
#else
#define REGIONAL_OFFSET(jp, us) (us)
#endif

// USA: CopyFieldMenuToVRAM_ov002_02155f4c
extern "C" ARM void CopyFieldMenuToVRAM_ov002_02155f4c(Struct_ov002_02155f4c_2 *menu) {
    char *menuBytes = (char *) menu;
    if (*(unsigned char *) (menuBytes + REGIONAL_OFFSET(0x1b87, 0x1cc3)) != 0) {
        func_ov023_021e76a8((Struct_ov002_02155f4c *) (menuBytes + REGIONAL_OFFSET(0x818, 0x8b4)));
    }
    if (*(char **) (menuBytes + REGIONAL_OFFSET(0x2298, 0x2468)) != 0) {
        CopyAccoladeDisplayToVRAM_ov023_021eb4f4(*(char **) (menuBytes + REGIONAL_OFFSET(0x2298, 0x2468)));
    }
    int var1 = *(int *) (menuBytes + REGIONAL_OFFSET(0x1a80, 0x1bb8));
    if (var1 != 0 && var1 == REGIONAL_OFFSET(0x1f, 0x1e) && *(int *) (menuBytes + REGIONAL_OFFSET(0x1a88, 0x1bc0)) > 4) {
        CopySkillPointAllocationWindowsToVRAM_ov013_02184aec(menuBytes + REGIONAL_OFFSET(0x1c20, 0x1d70));
    }
    if (*(int *) (menuBytes + REGIONAL_OFFSET(0x1a80, 0x1bb8)) != REGIONAL_OFFSET(0x1f, 0x1e)) {
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc *) (menuBytes + REGIONAL_OFFSET(0xe20, 0xec8)));
    }
    if (menu->yesNoWindows_0_[0] != 0) {
        if (*(char **) (menuBytes + REGIONAL_OFFSET(0x2298, 0x2468)) == 0) {
            ColorEffect_ConfigureAlphaBlend(0x4000050, 2, 1, 10, 6);
        }
        int *displayWindow = (int *) (menu->yesNoWindows_0_[0]->pWindow_10_ + 0x28);
        SetDisplayWindowInsideLayers_020e2d24(displayWindow, 0x11, 1);
        SetDisplayWindowEnabled_020e2cc4(
            (DisplayWindow_020439b0 *) displayWindow, IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc *) menu->yesNoWindows_0_[0]));
        ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834((YesNoWindow_020e2834 *) menu->yesNoWindows_0_[0]);
    }
    if (menu->yesNoWindows_0_[1] != 0) {
        int *displayWindow = (int *) (menu->yesNoWindows_0_[1]->pWindow_10_ + 0x28);
        SetDisplayWindowInsideLayers_020e2d24(displayWindow, 0x11, 1);
        SetDisplayWindowEnabled_020e2cc4(
            (DisplayWindow_020439b0 *) displayWindow, IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc *) menu->yesNoWindows_0_[1]));
        ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834((YesNoWindow_020e2834 *) menu->yesNoWindows_0_[1]);
    }
}
