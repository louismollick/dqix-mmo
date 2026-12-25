#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_020a1e54(int arg0);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021ba94c {
	char unknown_0_[0x8];
	SafeAllocator allocator_8_;
	void* pChurch_1c_;
};

// USA: FreeChurchTaskMemory_ov017_021ba94c
extern "C" ARM void FreeChurchTaskMemory_ov017_021ba94c(struct Struct_ov017_021ba94c* task) {
	if (task->pChurch_1c_ != NULL) {
		func_020a1e54(1);
		task->pChurch_1c_ = NULL;
	}

	void* block = task->allocator_8_.GetSignedAllocator();
	task->allocator_8_.Destroy();
	func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
}
