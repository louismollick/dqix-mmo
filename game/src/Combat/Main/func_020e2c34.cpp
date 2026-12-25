#include <globaldefs.h>
typedef void (*Type_020439b0)(int, int, int, int);
extern Type_020439b0 gSetWindowRectProcs_020f2bf4[][2];
struct DisplayWindow_020e2bd8_2;
extern "C" void ApplyDisplayWindowLayers_020e2c7c(struct DisplayWindow_020e2bd8_2* displayWindow);
struct DisplayWindow_020439b0_4 {
    unsigned char isEnabled_0_;
    unsigned char isSubScreen_1_;
    unsigned char windowIndex_2_;
    unsigned char unknown_3_;
    char unknown_4_[0x10];
    int left_14_;
    int top_18_;
    int right_1c_;
    int bottom_20_;
};
// USA: ApplyDisplayWindow_020e2c34
extern "C" ARM void ApplyDisplayWindow_020e2c34(struct DisplayWindow_020439b0_4* displayWindow) {
    if (displayWindow->isEnabled_0_ == 0) return;
    ApplyDisplayWindowLayers_020e2c7c((struct DisplayWindow_020e2bd8_2*)displayWindow);
    gSetWindowRectProcs_020f2bf4[displayWindow->isSubScreen_1_][displayWindow->windowIndex_2_](displayWindow->left_14_, displayWindow->top_18_, displayWindow->right_1c_, displayWindow->bottom_20_);
}
