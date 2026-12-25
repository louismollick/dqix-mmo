#include <globaldefs.h>

struct Struct_ov017_021d83f0_3 { int unknown_0_; int pCurrentMenu_4_; };
extern Struct_ov017_021d83f0_3 data_ov017_021d83f0;
extern "C" void DrawMenu3D_ov011_02184740(void*);

// USA: DrawMenuTask3D_ov017_021b2328
extern "C" ARM void DrawMenuTask3D_ov017_021b2328(void*) {
	if (data_ov017_021d83f0.pCurrentMenu_4_ != 0) {
		DrawMenu3D_ov011_02184740((void*)data_ov017_021d83f0.pCurrentMenu_4_);
	}
}
