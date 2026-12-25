#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Cache.h"

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void LoadToMainObjStandardPalette(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToSubObjStandardPalette(int arg0, int arg1, unsigned int arg2);

struct CanvasLayout_020e1674 {
    char unknown_0_[0x3e];
    unsigned char isSubScreen_3e_;
};
struct CanvasWindow_020e1674_2 {
    char unknown_0_[4];
    struct CanvasLayout_020e1674* pLayout_4_;
};
extern "C" void ApplyCanvasWindowTextColor_020e1674(struct CanvasWindow_020e1674_2* canvasWindow, int paletteEntry, int textColorIndex);

// USA: LoadCanvasWindowPalette_020e16f4
extern "C" ARM void LoadCanvasWindowPalette_020e16f4(struct CanvasWindow_020e1674_2* canvasWindow) {
    int paletteData;

    if (canvasWindow->pLayout_4_ == NULL) return;
    paletteData = *(int*)(GetResources_0200fb8c((int*)GameState::GetInstance()) + 0x2c);
    if (paletteData == 0) return;
    host_canvas_palette((const void*)(paletteData + 0xc), -1);
    CleanInvalidateCacheRange((const void*)((void*)(paletteData + 0xc)), 0x20);
    if (canvasWindow->pLayout_4_->isSubScreen_3e_ == 0) {
        LoadToMainObjStandardPalette(paletteData + 0xc, 0x1c0, 0x20);
    } else {
        LoadToSubObjStandardPalette(paletteData + 0xc, 0x1c0, 0x20);
    }
    CleanCacheRange((void*)(paletteData + 0xc), 0x20);
    ApplyCanvasWindowTextColor_020e1674(canvasWindow, 9, 0);
    ApplyCanvasWindowTextColor_020e1674(canvasWindow, 0xb, 0);
}
