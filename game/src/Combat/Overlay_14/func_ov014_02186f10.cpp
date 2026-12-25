#if defined(jpn)
#define R(j,u) (j)
#define data_ov008_0218b490 data_ov008_0218c0f1
#define data_ov014_021896d4 data_ov014_0218a4e4
#define data_ov014_0218981c data_ov014_0218a5fc
#define data_ov015_02193d20 data_ov015_02194850
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#define data_ov015_0219415c data_ov015_02194c9c
#define data_ov015_02194160 data_ov015_02194ca0
#define data_ov015_02194167 data_ov015_02194ca7
#define func_ov008_0218aee4 func_ov008_0218bb50
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int HighlightTouchedMenuLayoutText_02080dd4(void* layout, int windowId, int x, int y, unsigned char* isTouchedAgain, unsigned char isRedrawn);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

// USA: IsDefeatedMonsterListConfirmPressed_ov014_02186f10
extern "C" ARM int IsDefeatedMonsterListConfirmPressed_ov014_02186f10(char* defeatedMonsterList) {
    unsigned char isPressed = 0;

    if (g_keyManager.TestKeysPressed(0x401)) {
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
