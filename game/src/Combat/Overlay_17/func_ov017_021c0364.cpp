#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct VRAMBankSwitch_020979c0;
extern "C" void ResetVRAMBankSwitch_020979f4(VRAMBankSwitch_020979c0* bankSwitch);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern int gMainHeap_02114e20;

// USA: FreeDefeatedMonsterListTaskMemory_ov017_021c0364
extern "C" ARM void FreeDefeatedMonsterListTaskMemory_ov017_021c0364(char* task) {
	VRAMBankSwitch_020979c0* vramBankSwitch = *(VRAMBankSwitch_020979c0**)(task + 0x1c);
	if (vramBankSwitch != NULL) {
		ResetVRAMBankSwitch_020979f4(vramBankSwitch);
	}
	void* block = ((SafeAllocator*)(task + 0x8))->GetSignedAllocator();
	((SafeAllocator*)(task + 0x8))->Destroy();
	func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
}
