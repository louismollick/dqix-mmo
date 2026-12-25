#include "host.h"
#include <globaldefs.h>
#include "NitroSDK/Cache.h"

void CleanCacheRange(const void* addr, unsigned int size);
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

// USA: ApplyCanvasWindowTextColor_020e1674
extern "C" ARM void ApplyCanvasWindowTextColor_020e1674(struct CanvasWindow_020e1674_2* canvasWindow, int paletteEntry, int textColorIndex) {
    int paletteOffset, textColorAddress;
    if (textColorIndex < 0 || textColorIndex >= 2) return;
    textColorAddress = (int)((char*)canvasWindow + 0x22 + textColorIndex * 2);
    host_canvas_palette((const void*)textColorAddress, textColorIndex == 0 ? 10 : 5);
    paletteOffset = paletteEntry * 2;
    CleanInvalidateCacheRange((const void*)((const void*)(textColorAddress)), 2);
    paletteOffset += 0x1c0;
    if (canvasWindow->pLayout_4_->isSubScreen_3e_ == 0) {
        LoadToMainObjStandardPalette(textColorAddress, paletteOffset, 2);
    } else {
        LoadToSubObjStandardPalette(textColorAddress, paletteOffset, 2);
    }
    CleanCacheRange((const void*)(textColorAddress), 2);
}
