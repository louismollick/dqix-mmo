#include "host.h"
#include <globaldefs.h>


extern "C" void ResetYesNoWindowCursor_020e25cc(signed char* yesNoWindow);
extern "C" void BuildYesNoWindowText_020e1cdc(void* canvasWindow, void* objVRAMEnd);
struct YesNoWindow_020e2604;
extern "C" void UpdateYesNoWindowCursorPosition_020e2604(struct YesNoWindow_020e2604* yesNoWindow);

struct YesNoWindow_020e280c {
    unsigned char unknown_0_[0x10];
    void* pWindow_10_;   // 0x10
};

// USA: OpenYesNoWindow_020e280c
extern "C" ARM void OpenYesNoWindow_020e280c(struct YesNoWindow_020e280c* yesNoWindow, void* objVRAMEnd) {
    ++gInput.messagePage;
    gInput.yesNo = yesNoWindow;
    gInput.acceptsCancel = 0;
    ResetYesNoWindowCursor_020e25cc((signed char*)yesNoWindow);
    BuildYesNoWindowText_020e1cdc(yesNoWindow->pWindow_10_, objVRAMEnd);
    UpdateYesNoWindowCursorPosition_020e2604((struct YesNoWindow_020e2604*)yesNoWindow);
}
