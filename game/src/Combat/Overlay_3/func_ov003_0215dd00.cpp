#include <globaldefs.h>
#include "Input/Input.h"
#if defined(jpn)
enum { Enum_ov003_0215dd00_152 = 0xb0 };
#else
enum { Enum_ov003_0215dd00_152 = 0x98 };
#endif

extern "C" int HitTestCursorWindowTouch_0205d97c(void* windowManager);

// USA: IsInnMenuCancelPressed_ov003_0215dd00
extern "C" ARM int IsInnMenuCancelPressed_ov003_0215dd00(char* inn) {
    if (g_keyManager.TestKeysPressed(2)) {
        return 1;
    }
    return HitTestCursorWindowTouch_0205d97c(inn + Enum_ov003_0215dd00_152) == 2;
}
