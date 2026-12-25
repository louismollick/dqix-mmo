#include <globaldefs.h>
#include "Input/Input.h"

struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);

// USA: IsChurchMenuConfirmPressed_ov003_0215b328
extern "C" ARM int IsChurchMenuConfirmPressed_ov003_0215b328(char* church) {
    int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(church + 0xf4), 0x14);
    int isAPressed = g_keyManager.TestKeysPressed(1);
    int isXPressed = g_keyManager.TestKeysPressed(0x400);
    return (isEntryTouchedAgain | (isAPressed | isXPressed)) != 0;
}
