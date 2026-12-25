#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int HitTestCursorWindowTouch_0205d97c(void* windowManager);

// USA: IsChurchMenuCancelPressed_ov003_0215b370
extern "C" ARM int IsChurchMenuCancelPressed_ov003_0215b370(void* church, int isTouchCancelAllowed) {
    if (g_keyManager.TestKeysPressed(2) != 0) return 1;
    if (isTouchCancelAllowed == 0) goto ret0;
    if (HitTestCursorWindowTouch_0205d97c((char*)church + 0xf4) == 2) return 1;
ret0:
    return 0;
}
