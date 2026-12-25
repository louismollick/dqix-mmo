#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int HitTestCursorWindowTouch_0205d97c(int);

// USA: IsPanelMenuCancelPressed_ov000_0217ab48
extern "C" ARM int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel) {
    char* panelBytes = (char*)panel;
    int isCancelKeyPressed = g_keyManager.TestKeysPressed(0x802);
    int touchHit = HitTestCursorWindowTouch_0205d97c(*(int*)(panelBytes + 0x38));
    if ((isCancelKeyPressed | (touchHit == 2)) != 0) {
        return 1;
    }
    return 0;
}
