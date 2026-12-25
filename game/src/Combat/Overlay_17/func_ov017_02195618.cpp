#include <globaldefs.h>
#include "Resource/Brightness.h"



extern "C" void* func_0202ae18(void);
struct LocalWireless_0202b2f0;
extern "C" void ClearLocalWirelessPlayerDisconnected_0202c600(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void* func_0202ae24(void);
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void);

struct Struct_ov017_02195618 { unsigned char unknown_0_[
0x42e2
]; unsigned char unknown_42e2_; };

// USA: func_ov017_02195618
extern "C" ARM void func_ov017_02195618(unsigned char* arg0) {
	void* var0 = func_0202ae18();
	SetFlags00((GameResources*)arg0, 2);
	((Struct_ov017_02195618*)arg0)->unknown_42e2_ = 1;
	ClearLocalWirelessPlayerDisconnected_0202c600((struct LocalWireless_0202b2f0*)var0, 0);
	func_0202ae24();
	ResetLocalWirelessPacketQueue_0205e22c();
}
