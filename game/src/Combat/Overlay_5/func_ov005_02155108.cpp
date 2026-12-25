#if defined(jpn)
#define R(j,u) (j)
#define func_ov005_02155d6c func_ov005_0215735c
#define func_ov005_02159c88 func_ov005_0215b1d4
#define func_ov005_0215a2c8 func_ov005_0215b81c
#define func_ov005_0215a37c func_ov005_0215b8d0
#define func_ov005_0215a3bc func_ov005_0215b910
#define func_ov005_0215a418 func_ov005_0215b96c
#define func_ov005_0215aa44 func_ov005_0215bf64
#define func_ov005_0215ae7c func_ov005_0215c33c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Graphics/BGLayer.h"

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc* windowManager);
extern "C" void func_ov005_0215a620(void* arg0);
struct DisplayWindow_020439b0;
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int* displayWindow, int layers, int isEffectEnabled);
extern "C" void func_ov005_0215ae7c(void* arg0);
struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" void SetDisplayWindowEnabled_020e2cc4(struct DisplayWindow_020439b0* displayWindow, int isEnabled);
struct YesNoWindow_020e2834;
extern "C" void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(struct YesNoWindow_020e2834* yesNoWindow);
extern "C" void func_ov005_02155d6c(void* arg0);

// USA: CopyEquipMenuToVRAM_ov005_02155108
extern "C" ARM void CopyEquipMenuToVRAM_ov005_02155108(void* equipMenuUI) {
    unsigned char* equipMenuUIBytes = (unsigned char*)equipMenuUI;

    if (*(unsigned char*)(equipMenuUIBytes + 0x3000 + R(0xd3c, 0xdc4)) != 0xff) return;

    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)(equipMenuUIBytes + R(0xee0, 0x2e4 + 0xc00)));
    func_ov005_0215a620(equipMenuUI);

    if (*(int*)(equipMenuUIBytes + 0x3000 + R(0xd44, 0xdcc)) & 0x100) {
        ((BGLayer*)(equipMenuUIBytes + R(0xea0, 0x2a4 + 0xc00)))->UploadIndexBuffer((const void*)(0));
        *(int*)(equipMenuUIBytes + 0x3000 + R(0xd44, 0xdcc)) &= ~0x100;
    }

    if (*(int*)(equipMenuUIBytes + 0x3000 + R(0xd44, 0xdcc)) & 0x200) {
        func_ov005_0215ae7c(equipMenuUI);
        *(int*)(equipMenuUIBytes + 0x3000 + R(0xd44, 0xdcc)) &= ~0x200;
    }

    if (*(void**)(equipMenuUIBytes + R(0xe60, 0xe64)) != NULL) {
        unsigned char* window = *(unsigned char**)((unsigned char*)(*(void**)(equipMenuUIBytes + R(0xe60, 0xe64))) + 0x10);
        int isOpen;
        SetDisplayWindowInsideLayers_020e2d24((int*)(window + 0x28), 0x1f, 1);
        isOpen = IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)*(void**)(equipMenuUIBytes + R(0xe60, 0xe64)));
        SetDisplayWindowEnabled_020e2cc4((struct DisplayWindow_020439b0*)(window + 0x28), isOpen);
        ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834((struct YesNoWindow_020e2834*)*(void**)(equipMenuUIBytes + R(0xe60, 0xe64)));
    }

    func_ov005_02155d6c(equipMenuUI);
}
