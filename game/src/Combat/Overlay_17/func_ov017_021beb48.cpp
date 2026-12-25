#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void* GetEffectManager_02057924(void* arg0);
extern "C" void RemoveEffectResource_02057f00(void* effectManager, int effectId);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

struct Struct_ov017_021beb48 {
	char unknown_0_[0x24];
	SafeAllocator allocator_24_;
};

// USA: func_ov017_021beb48
extern "C" ARM void func_ov017_021beb48(struct Struct_ov017_021beb48* arg0) {
	RemoveEffectResource_02057f00(GetEffectManager_02057924(arg0), 5);

	void* var0 = arg0->allocator_24_.GetSignedAllocator();
	if (var0 != NULL) {
		arg0->allocator_24_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, var0);
	}

	LoadFileTables_020a0c0c();
}
