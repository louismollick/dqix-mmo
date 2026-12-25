#include <globaldefs.h>

extern "C" int OpenWirelessSession_ov031_02243850(void*);
extern "C" void CloseWirelessSession_ov031_022439d8(void*);

// USA: func_ov031_022436c0
extern "C" ARM void func_ov031_022436c0(void* arg0) {
	if (OpenWirelessSession_ov031_02243850(arg0) < 0) {
		CloseWirelessSession_ov031_022439d8(arg0);
	}
}
