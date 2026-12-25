#if defined(jpn)
#define R(j,u) (j)
#define func_ov006_02155480 func_ov006_02156b68
#define data_ov011_021889a0 data_ov011_02189700
#define data_ov013_02187dd8 data_ov013_02188cf0
#define func_ov006_02154fe4 func_ov006_02156730
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_ov002_021682c0 {
	SafeAllocator* pAllocators_0_;
};

extern int data_ov013_02187dd8[R(4,5)];

// USA: CreateSkillEntriesPanelAllocators_ov013_02186e74
extern "C" ARM void CreateSkillEntriesPanelAllocators_ov013_02186e74(struct Struct_ov002_021682c0* panel, SafeAllocator* allocator) {
	unsigned char i;

	if (allocator == NULL) return;

	panel->pAllocators_0_ = (SafeAllocator*)allocator->Allocate(R(0x50,0x64));

	for (i = 0; i < R(4,5); i++) {
		SafeAllocator* panelAllocator = (SafeAllocator*)((char*)panel->pAllocators_0_ + i * 0x14);
		int size;
		void* buffer;
		panelAllocator->ResetAllocatorPointer();
		size = data_ov013_02187dd8[i];
		buffer = allocator->Allocate(size);
		panelAllocator->CreateTypeA(buffer, size);
	}
}
