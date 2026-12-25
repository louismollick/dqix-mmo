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
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021c1a24 {
	char unknown_0_[8];
	SafeAllocator allocator_8_;
	unsigned char step_1c_;
	unsigned char isOpenedFromField_1d_;
	unsigned char unknown_1e_[2];
	int pProfileMenu_20_;
};

// USA: FreeProfileSettingsTaskMemory_ov017_021c1a24
extern "C" ARM void FreeProfileSettingsTaskMemory_ov017_021c1a24(struct Struct_ov017_021c1a24* task) {
	if (task->pProfileMenu_20_ != 0) {
		task->pProfileMenu_20_ = 0;
		#if !defined(jpn)
		if (task->isOpenedFromField_1d_ != 0) {
			func_020a1e54(1);
		}
		#endif
		PopSubOverlay_020a1f4c(1);
	}

	void* block = task->allocator_8_.GetSignedAllocator();
	if (block != NULL) {
		task->allocator_8_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
	}

	task->allocator_8_.ResetAllocatorPointer();
	task->step_1c_ = 0;
}
