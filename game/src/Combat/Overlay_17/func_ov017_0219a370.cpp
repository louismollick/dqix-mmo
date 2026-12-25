#include <globaldefs.h>

struct Struct_ov017_0219a370 { char unknown_0_[0x78]; int unknown_78_; };

// USA: func_ov017_0219a370
extern "C" ARM int func_ov017_0219a370(unsigned char* arg0) {
	Struct_ov017_0219a370* var0 = (Struct_ov017_0219a370*)(arg0 + 0x4000);
	return var0->unknown_78_ >= 4;
}
