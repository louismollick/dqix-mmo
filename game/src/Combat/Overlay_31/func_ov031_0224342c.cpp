#include <globaldefs.h>

extern int data_ov031_02291e04;
extern int gWifiAccountRecord_ov031_02291e68;
extern "C" void func_ov031_022115d8(void* arg0, int arg1);

enum { Enum_ov031_0224342c_16 = 0x10 };

// USA: func_ov031_0224342c
extern "C" ARM void func_ov031_0224342c(int arg0) {
	*(int*)((char*)&data_ov031_02291e04 + Enum_ov031_0224342c_16) = arg0;
	func_ov031_022115d8(&gWifiAccountRecord_ov031_02291e68, arg0);
}
