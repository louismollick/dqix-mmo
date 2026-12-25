#include <globaldefs.h>

struct Struct_ov017_021d83f0_4 { int unknown_0_; int pCurrentMenu_4_; };
extern Struct_ov017_021d83f0_4 data_ov017_021d83f0;
extern "C" void DrawMenu2D_ov011_02184750(int);

// USA: DrawMenuTask2D_ov017_021b2348
extern "C" ARM void DrawMenuTask2D_ov017_021b2348(void*) {
	if (data_ov017_021d83f0.pCurrentMenu_4_ != 0) {
		DrawMenu2D_ov011_02184750(data_ov017_021d83f0.pCurrentMenu_4_);
	}
}
