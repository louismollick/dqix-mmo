#include <globaldefs.h>

extern "C" void func_ov017_021a4368(int arg0, void* arg1);

// USA: CopyTaskQueueToVRAM_ov017_021a4358
extern "C" ARM void CopyTaskQueueToVRAM_ov017_021a4358(int queue) {
	func_ov017_021a4368(queue, *(void**)queue);
}
