#include <globaldefs.h>

extern "C" void* AppendCameraOrbitCommand_ov001_02158e0c(int cameraCommandPlayer);

// USA: func_ov001_021590dc
extern "C" ARM void* func_ov001_021590dc(int arg0, int arg1) {
	int* var0 = (int*)AppendCameraOrbitCommand_ov001_02158e0c(arg0);
	if (var0) {
		var0[0] = 0xa;
		var0[7] = arg1;
	}
	return var0;
}
