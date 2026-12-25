#include <globaldefs.h>

struct Struct_ov017_021d83f0_5 { int unknown_0_; int pCurrentMenu_4_; };
extern Struct_ov017_021d83f0_5 data_ov017_021d83f0;
extern "C" void CopyMenuToVRAM_ov011_02184760(int);

// USA: CopyMenuTaskToVRAM_ov017_021b2368
extern "C" ARM void CopyMenuTaskToVRAM_ov017_021b2368(void*) {
	if (data_ov017_021d83f0.pCurrentMenu_4_ != 0) {
		CopyMenuToVRAM_ov011_02184760(data_ov017_021d83f0.pCurrentMenu_4_);
	}
}
