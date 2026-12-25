#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern int gMainHeap_02114e20;
extern int gReleasedAllocatorIndices_ov017_021d665c[];

// USA: func_ov017_021a0790
extern "C" ARM void func_ov017_021a0790(char* arg0) {
	for (int var0 = 0; gReleasedAllocatorIndices_ov017_021d665c[var0] > -1; var0++) {
		int var1 = gReleasedAllocatorIndices_ov017_021d665c[var0] * 0x14;
		void* var2 = ((SafeAllocator*)(arg0 + 0x38 + var1))->GetSignedAllocator();
		if (var2) {
			((SafeAllocator*)(arg0 + 0x38 + var1))->Destroy();
			func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, var2);
		}
	}
}
