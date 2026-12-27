#include "host.h"
#include <globaldefs.h>

struct CanvasWindow_020e1cb8;

extern "C" void CloseCanvasWindow_020e1cb8(struct CanvasWindow_020e1cb8* canvasWindow);
extern "C" void ResetYesNoWindowCursor_020e25cc(signed char* yesNoWindow);

struct YesNoWindow_020e25e8 {
    char unknown_0_[0x10];
    struct CanvasWindow_020e1cb8* pWindow_10_;
};

// USA: CloseYesNoWindow_020e25e8
extern "C" ARM void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow) {
    if (gInput.yesNo == yesNoWindow) gInput.yesNo = nullptr;
    CloseCanvasWindow_020e1cb8(yesNoWindow->pWindow_10_);
    ResetYesNoWindowCursor_020e25cc((signed char*)yesNoWindow);
}
