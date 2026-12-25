#include <globaldefs.h>
#include "Input/Input.h"

struct MenuLayout_0207fdcc_2;
extern "C" int IsPointInMenuLayoutWindow_02080d54(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int x, int y);

// USA: IsDefeatedMonsterListCancelPressed_ov014_02186ff0
extern "C" ARM int IsDefeatedMonsterListCancelPressed_ov014_02186ff0(char* defeatedMonsterList) {
	int isPressed = 0;

	if (g_keyManager.TestKeysPressed(2)) {
		isPressed = 1;
	}

	if (g_touchInput.pressed_ != 0) {
		int x, y;
		g_touchInput.GetTouchPoint(&x, &y);
		short windowId = *(short*)(defeatedMonsterList + 0x170);
		struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)(defeatedMonsterList + 0xc0);
		if (!IsPointInMenuLayoutWindow_02080d54(menuLayout, windowId, (short)x, (short)y)) {
			isPressed = 1;
		}
	}

	return isPressed;
}
