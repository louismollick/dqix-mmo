#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021aeea8 {
	char unknown_0_[0x2c];
	SafeAllocator spriteAllocator_2c_;
};

// USA: FreeFieldItemSpotPickupAllocator_ov017_021aeea8
extern "C" ARM void FreeFieldItemSpotPickupAllocator_ov017_021aeea8(struct Struct_ov017_021aeea8* task) {
	void* allocatorHeader = task->spriteAllocator_2c_.GetSignedAllocator();
	if (allocatorHeader != NULL) {
		task->spriteAllocator_2c_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, allocatorHeader);
	}
}
