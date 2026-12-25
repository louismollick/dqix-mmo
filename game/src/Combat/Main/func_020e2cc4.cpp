#include <globaldefs.h>
typedef int (*Type_020439b0_2)();
typedef void (*Type_020439b0_3)(int);
extern Type_020439b0_2 gReadDisplayWindowsProcs_020f2bdc[];
extern Type_020439b0_3 gWriteDisplayWindowsProcs_020f2bec[];
struct DisplayWindow_020439b0 {
    unsigned char unknown_0_;
    unsigned char isSubScreen_1_;
    unsigned char windowIndex_2_;
};
// USA: SetDisplayWindowEnabled_020e2cc4
extern "C" ARM void SetDisplayWindowEnabled_020e2cc4(struct DisplayWindow_020439b0* displayWindow, int isEnabled) {
    int enabledWindows;
    if (displayWindow->unknown_0_ == isEnabled) return;
    displayWindow->unknown_0_ = isEnabled;
    enabledWindows = gReadDisplayWindowsProcs_020f2bdc[displayWindow->isSubScreen_1_]();
    if (isEnabled) enabledWindows |= 1 << displayWindow->windowIndex_2_;
    else enabledWindows &= ~(1 << displayWindow->windowIndex_2_);
    gWriteDisplayWindowsProcs_020f2bec[displayWindow->isSubScreen_1_](enabledWindows);
}
