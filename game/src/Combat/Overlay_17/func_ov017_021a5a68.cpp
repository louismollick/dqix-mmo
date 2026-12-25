#include <globaldefs.h>

extern int gFieldMenu_ov017_021d83ac;
extern "C" void func_ov002_0216c28c(int, int);

// USA: func_ov017_021a5a68
extern "C" ARM void func_ov017_021a5a68(void*, int arg1) {
	if (gFieldMenu_ov017_021d83ac != 0) {
		func_ov002_0216c28c(gFieldMenu_ov017_021d83ac, arg1);
	}
}
