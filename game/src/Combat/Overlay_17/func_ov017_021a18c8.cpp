#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void ReleaseEquipMenuResources_ov023_021e2f38(void* equipMenu);
extern "C" void func_020a1e54(int arg0);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021a18c8 {
	char unknown_0_[0x8];
	SafeAllocator allocator_8_;
};

// USA: ReleaseEquipMenu_ov017_021a18c8
extern "C" ARM void ReleaseEquipMenu_ov017_021a18c8(struct Struct_ov017_021a18c8* task) {
	int equipMenu = *(int*)((char*)task + 0x1c);
	if (equipMenu != 0) {
		ReleaseEquipMenuResources_ov023_021e2f38((void*)equipMenu);
		*(int*)((char*)task + 0x1c) = 0;
		func_020a1e54(1);
		PopSubOverlay_020a1f4c(1);
	}

	void* heapBlock = task->allocator_8_.GetSignedAllocator();
	if (heapBlock != NULL) {
		task->allocator_8_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, heapBlock);
	}
}
