#include <globaldefs.h>

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc* windowManager);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int* displayWindow, int layers, int isEffectEnabled);
struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
struct DisplayWindow_020439b0;
extern "C" void SetDisplayWindowEnabled_020e2cc4(struct DisplayWindow_020439b0* displayWindow, int isEnabled);
struct YesNoWindow_020e2834;
extern "C" void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(struct YesNoWindow_020e2834* yesNoWindow);

// USA: CopyChurchWindowsToVRAM_ov003_02159100
extern "C" ARM void CopyChurchWindowsToVRAM_ov003_02159100(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;

    if (*(signed char*)(churchBytes + 0x588) == 0) return;
    if (*(unsigned char*)(churchBytes + 0x587) != 0) return;

    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)(churchBytes + 0xf4));

    if (*(void**)(churchBytes + 0x570) == NULL) return;

    unsigned char* window = *(unsigned char**)((char*)(*(void**)(churchBytes + 0x570)) + 0x10);
    int isYesNoWindowOpen;
    SetDisplayWindowInsideLayers_020e2d24((int*)(window + 0x28), 0x11, 1);
    isYesNoWindowOpen = IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)*(void**)(churchBytes + 0x570));
    SetDisplayWindowEnabled_020e2cc4((struct DisplayWindow_020439b0*)(window + 0x28), isYesNoWindowOpen);
    ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834((struct YesNoWindow_020e2834*)*(void**)(churchBytes + 0x570));
}
