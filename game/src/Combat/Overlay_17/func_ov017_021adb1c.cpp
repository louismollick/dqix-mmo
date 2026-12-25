#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021adb1c {
	char unknown_0_[0x8];
	SafeAllocator allocator_8_;
};

// USA: FreeTeleportTaskAllocator_ov017_021adb1c
extern "C" ARM void FreeTeleportTaskAllocator_ov017_021adb1c(struct Struct_ov017_021adb1c* task) {
	void* block = task->allocator_8_.GetSignedAllocator();
	if (block != NULL) {
		task->allocator_8_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
	}
}
