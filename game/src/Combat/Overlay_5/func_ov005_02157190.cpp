#include <globaldefs.h>
#include "Input/Input.h"

// USA: IsEquipMenuConfirmPressed_ov005_02157190
extern "C" ARM int IsEquipMenuConfirmPressed_ov005_02157190(void*) {
	int isConfirmPressed = 0;
	if (!g_keyManager.TestKeysPressed(0x30)) {
		if (g_keyManager.TestKeysPressed(0x401)) isConfirmPressed = 1;
	}
	return isConfirmPressed;
}
