#include <globaldefs.h>
#include "Input/Input.h"

struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern int data_ov000_02184294;

#if defined(jpn)
enum { Enum_ov000_0217c594_8 = 0 };
#else
enum { Enum_ov000_0217c594_8 = 8 };
#endif

// USA: IsBattleMenuConfirmPressed_ov000_0217c594
extern "C" ARM int IsBattleMenuConfirmPressed_ov000_0217c594(void* battleUI, int delay) {
    unsigned char* battleUIBytes = (unsigned char*)battleUI;
    unsigned char delayCount = battleUIBytes[0x956];
    if ((int)delayCount < delay) {
        delayCount = delayCount + 1;
        battleUIBytes[0x956] = delayCount;
        return 0;
    }
    *(void**)((char*)&data_ov000_02184294 + Enum_ov000_0217c594_8) = battleUI;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(battleUIBytes + 0x188), 0x14);
    return (isConfirmKeyPressed | isEntryTouchedAgain) != 0;
}
