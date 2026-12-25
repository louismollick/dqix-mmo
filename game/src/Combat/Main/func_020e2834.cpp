#include <globaldefs.h>

struct CanvasLayout_020e1674 {
    char unknown_0_[0x3e];
    unsigned char isSubScreen_3e_;
};
struct CanvasWindow_020e1674_2 {
    char unknown_0_[4];
    struct CanvasLayout_020e1674* pLayout_4_;
};
extern "C" void ApplyCanvasWindowTextColor_020e1674(struct CanvasWindow_020e1674_2* canvasWindow, int paletteEntry, int textColorIndex);

extern "C" void UpdateCanvasDisplayWindow_020e1a74(struct CanvasWindow_020e1674_2* canvasWindow);

struct YesNoWindow_020e2834 {
    char unknown_0_[0x10];
    struct CanvasWindow_020e1674_2* pWindow_10_;
    signed char cursorIndex_14_;
    char unknown_15_[0x17 - 0x15];
    unsigned char isTouchSelected_17_;
};

// USA: ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834
extern "C" ARM void ApplyYesNoWindowTextColorsAndDisplayWindow_020e2834(struct YesNoWindow_020e2834* yesNoWindow)
{
    *(short*)((char*)yesNoWindow->pWindow_10_ + 0x22) = 0x7fff;
    *(short*)((char*)yesNoWindow->pWindow_10_ + 0x24) = 0xf0a;

    if (yesNoWindow->isTouchSelected_17_ != 0) {
        if (yesNoWindow->cursorIndex_14_ == 0) {
            ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 9, 1);
            ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 0xb, 0);
        } else {
            ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 9, 0);
            ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 0xb, 1);
        }
    } else {
        ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 9, 0);
        ApplyCanvasWindowTextColor_020e1674(yesNoWindow->pWindow_10_, 0xb, 0);
    }

    UpdateCanvasDisplayWindow_020e1a74(yesNoWindow->pWindow_10_);
}
