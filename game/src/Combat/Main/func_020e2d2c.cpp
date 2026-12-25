#include <globaldefs.h>

struct DisplayWindow_020439b0_3 {
    unsigned char unknown_0_[0x14];
    int left_14_;
    int top_18_;
    int right_1c_;
    int bottom_20_;
};

// USA: SetDisplayWindowRect_020e2d2c
extern "C" ARM void SetDisplayWindowRect_020e2d2c(struct DisplayWindow_020439b0_3* displayWindow, int x, int y, int width, int height) {
    displayWindow->left_14_ = x;
    displayWindow->top_18_ = y;
    displayWindow->right_1c_ = x + width;
    displayWindow->bottom_20_ = y + height;
}
