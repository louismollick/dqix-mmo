#include <globaldefs.h>
#include "NitroSDK/Memory.h"

struct DisplayWindow_020439b0;
extern "C" void SetDisplayWindowEnabled_020e2cc4(struct DisplayWindow_020439b0*, int);
struct DisplayWindow_020e2bd8_2;
extern "C" void ApplyDisplayWindowLayers_020e2c7c(struct DisplayWindow_020e2bd8_2*);

struct DisplayWindow_020e2bd8 {
    unsigned char isEnabled_0_;
    unsigned char isSubScreen_1_;
    unsigned char windowIndex_2_;
    unsigned char unknown_3_;
    int insideLayers_4_;
    int isInsideEffectEnabled_8_;
    int outsideLayers_c_;
    int isOutsideEffectEnabled_10_;
    unsigned char rect_14_[0x10];
};

// USA: InitDisplayWindow_020e2bd8
extern "C" ARM void InitDisplayWindow_020e2bd8(struct DisplayWindow_020e2bd8* displayWindow, int isSubScreen, int windowIndex) {
    displayWindow->isEnabled_0_ = 0;
    displayWindow->isSubScreen_1_ = isSubScreen;
    displayWindow->windowIndex_2_ = windowIndex;
    VectorizedMemset(displayWindow->rect_14_, 0, 0x10);
    displayWindow->insideLayers_4_ = 5;
    displayWindow->isInsideEffectEnabled_8_ = 1;
    displayWindow->outsideLayers_c_ = 0x1f;
    displayWindow->isOutsideEffectEnabled_10_ = 1;
    SetDisplayWindowEnabled_020e2cc4((struct DisplayWindow_020439b0*)displayWindow, 0);
    ApplyDisplayWindowLayers_020e2c7c((struct DisplayWindow_020e2bd8_2*)displayWindow);
}
