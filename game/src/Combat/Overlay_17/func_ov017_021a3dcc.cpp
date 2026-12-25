#include <globaldefs.h>

extern "C" void func_ov017_021a3ddc(int arg0, void* arg1);

// USA: DrawTaskQueue3D_ov017_021a3dcc
extern "C" ARM void DrawTaskQueue3D_ov017_021a3dcc(int queue) {
	func_ov017_021a3ddc(queue, *(void**)queue);
}
