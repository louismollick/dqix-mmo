#define R(j,u) (u)
#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int HighlightTouchedMenuLayoutText_02080dd4(void* layout, int windowId, int x, int y, unsigned char* isTouchedAgain, unsigned char isRedrawn);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

// USA: IsDefeatedMonsterListConfirmPressed_ov014_02186f10
extern "C" ARM int IsDefeatedMonsterListConfirmPressed_ov014_02186f10(char* defeatedMonsterList) {
    unsigned char isPressed = 0;

    extern bool PickLayoutList(short*);
    if (g_keyManager.TestKeysPressed(0x401) || PickLayoutList(*(short**)(defeatedMonsterList + 0xd0))) {
        isPressed = 1;
    }

    if (g_touchInput.pressed_ != 0 && *(short**)(defeatedMonsterList + 0xd0) != 0) {
        int x, y;
        g_touchInput.GetTouchPoint(&x, &y);
        int touchedTextId = HighlightTouchedMenuLayoutText_02080dd4(*(void**)(defeatedMonsterList + 0xc0), *(short*)(defeatedMonsterList + 0x170), (short)x, (short)y, &isPressed, 1);
        if (touchedTextId < 0) {
            return 0;
        }
        *(*(short**)(defeatedMonsterList + 0xd0)) = (short)touchedTextId;
        short cursorTextId = *(*(short**)(defeatedMonsterList + 0xd0));
        if (*(short*)(defeatedMonsterList + 0x178) != cursorTextId) {
            *(short*)(*(char**)(defeatedMonsterList + 0xc0) + R(0x2a, 0x36)) = cursorTextId;
            OpenMenuLayoutWindow_020813ec(*(void**)(defeatedMonsterList + 0xc0), *(short*)(defeatedMonsterList + 0x170));
        }
    }

    return isPressed;
}
