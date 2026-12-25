#include <globaldefs.h>

extern "C" void func_ov027_021dca40(int arg0);

struct Struct_ov027_021e33e0_10 {
	unsigned char unknown_0_[0xc];
	char* pMultibootParent_c_;
};

extern Struct_ov027_021e33e0_10 gMultibootWireless_ov027_021e33e0;

// USA: func_ov027_021dcc24
extern "C" ARM void func_ov027_021dcc24(int arg0) {
	*(int*)(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_ + 0x1000 + 0x320) = 1;
	func_ov027_021dca40(arg0);
}
