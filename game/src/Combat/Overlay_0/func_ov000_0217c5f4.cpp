#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int HitTestCursorWindowTouch_0205d97c(void*);

// USA: IsBattleMenuCancelPressed_ov000_0217c5f4
extern "C" ARM int IsBattleMenuCancelPressed_ov000_0217c5f4(void* battleUI) {
    char* battleUIBytes = (char*)battleUI;
    int isCancelKeyPressed = g_keyManager.TestKeysPressed(0x802);
    int touchHit = HitTestCursorWindowTouch_0205d97c(battleUIBytes + 0x188);
    if ((isCancelKeyPressed | (touchHit == 2)) != 0) {
        return 1;
    }
    return 0;
}
