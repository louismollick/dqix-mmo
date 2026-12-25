#include <globaldefs.h>

extern int gAbbeyMenu_ov017_021d8478;
extern "C" void CopyAbbeyMenuToVRAM_ov003_02154fd0(int);

// USA: func_ov017_021c166c
extern "C" ARM void func_ov017_021c166c(void*) {
	if (gAbbeyMenu_ov017_021d8478 != 0) {
		CopyAbbeyMenuToVRAM_ov003_02154fd0(gAbbeyMenu_ov017_021d8478);
	}
}
