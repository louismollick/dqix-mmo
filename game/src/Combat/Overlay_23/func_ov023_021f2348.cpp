#include <globaldefs.h>

struct Struct_ov023_021f2348 {
	char unknown_0_[0x438];
	unsigned short flags_438_;
};

// USA: SetAccoladeDisplayFirstAwardFlag_ov023_021f2348
extern "C" ARM void SetAccoladeDisplayFirstAwardFlag_ov023_021f2348(void* display, int isFirstAward) {
	Struct_ov023_021f2348* var0 = (Struct_ov023_021f2348*)display;
	if (isFirstAward != 0) var0->flags_438_ |= 0x400;
	else var0->flags_438_ &= ~0x400;
}
