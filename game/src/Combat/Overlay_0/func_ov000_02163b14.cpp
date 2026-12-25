#include <globaldefs.h>

extern "C" int GetCurrentSubOverlay_020a1fa8(void);
extern "C" void RemoveMemberFromBattle_ov026_021dbd1c(void* battleScene, void* memberIndex, int isCommandInputRestarted);

// USA: func_ov000_02163b14
extern "C" ARM void func_ov000_02163b14(void* arg0, void* arg1) {
	int var0 = GetCurrentSubOverlay_020a1fa8();
	if (var0 != 3) {
		return;
	}
	RemoveMemberFromBattle_ov026_021dbd1c(arg0, arg1, 1);
}
