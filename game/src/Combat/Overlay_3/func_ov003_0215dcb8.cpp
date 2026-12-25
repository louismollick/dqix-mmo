#include <globaldefs.h>
#include "Input/Input.h"
#if defined(jpn)
enum { Enum_ov003_0215dcb8_152 = 0xb0 };
#else
enum { Enum_ov003_0215dcb8_152 = 0x98 };
#endif

struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);

// USA: IsInnMenuConfirmPressed_ov003_0215dcb8
extern "C" ARM int IsInnMenuConfirmPressed_ov003_0215dcb8(char* inn) {
    int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(inn + Enum_ov003_0215dcb8_152), 0x14);
    int isAPressed = g_keyManager.TestKeysPressed(1);
    int isXPressed = g_keyManager.TestKeysPressed(0x400);
    return (isEntryTouchedAgain | (isAPressed | isXPressed)) != 0;
}
