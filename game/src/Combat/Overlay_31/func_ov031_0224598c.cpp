#include <globaldefs.h>

extern int gWirelessConnectState_ov031_02291f24;

// USA: func_ov031_0224598c
extern "C" ARM int func_ov031_0224598c(void) {
	return *(int*)((char*)&gWirelessConnectState_ov031_02291f24 + 0x10);
}
