#include <globaldefs.h>

extern "C" void ClearPanelCommand_ov000_0217f518(void*);
extern "C" void func_ov000_0217636c(void*, int);

struct Struct_ov000_02170fd0 {
	unsigned char unknown_0_[0x38];
	int pWindowManager_38_;
};

// USA: OpenPanelCommandMenu_ov000_02170fd0
extern "C" ARM void OpenPanelCommandMenu_ov000_02170fd0(struct Struct_ov000_02170fd0* panel, int hasFrame) {
	ClearPanelCommand_ov000_0217f518(panel);
	if (panel->pWindowManager_38_ != 0) {
		func_ov000_0217636c(panel, hasFrame);
	}
}
