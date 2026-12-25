#if defined(jpn)
#define func_ov005_02158e04 func_ov005_0215a36c
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void func_ov005_02158e04(void *arg0, unsigned int arg1);

// USA: UpdateEquipMenuItemCommandMode_ov005_0215c034
extern "C" ARM void UpdateEquipMenuItemCommandMode_ov005_0215c034(void *equipMenuUI) {
	unsigned int tickCount = GameState::GetInstance()->GetTickCount();
	if (tickCount == 0) tickCount = 1;
	func_ov005_02158e04(equipMenuUI, tickCount);
}
