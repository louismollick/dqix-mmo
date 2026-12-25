#define R(j,u) (u)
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
