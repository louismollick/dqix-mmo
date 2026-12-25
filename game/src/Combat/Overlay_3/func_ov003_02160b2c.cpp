#include <globaldefs.h>

extern "C" int GetMessageWindow_020421a0();

struct Struct_ov003_0215fce8_2 { char unknown_0_[0x464]; unsigned int unknown_464_; };

// USA: func_ov003_02160b2c
extern "C" ARM void func_ov003_02160b2c(Struct_ov003_0215fce8_2* arg0) {
	if (!(arg0->unknown_464_ & 0x20000)) {
		*(unsigned char*)(GetMessageWindow_020421a0() + 0x1000 + 0x9ae) = 0;
	}
}
