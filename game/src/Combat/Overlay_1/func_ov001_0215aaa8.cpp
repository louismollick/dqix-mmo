#include <globaldefs.h>

extern int data_ov001_021658b8[];

// USA: SetScriptAllocator_ov001_0215aaa8
extern "C" ARM void SetScriptAllocator_ov001_0215aaa8(int allocatorIndex, int allocator) {
	data_ov001_021658b8[allocatorIndex] = allocator;
}
