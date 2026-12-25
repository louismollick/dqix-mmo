#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

// USA: ResetCompanionCreationTask_ov003_0217e630
extern "C" ARM void ResetCompanionCreationTask_ov003_0217e630(void* task, signed char vocation) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	*(unsigned char*)((char*)task + 0x0) = 0x18;
	*(int*)((char*)task + 0x20) = 0;
	*(int*)((char*)task + 0x1c) = 0;
	*(signed char*)((char*)task + 0xb4) = vocation;
	((SafeAllocator*)((char*)task + 0x8))->ResetAllocatorPointer();
	*(unsigned short*)((char*)task + 0xa0) = 0;
	*(int*)((char*)task + 0xa4) = 0;
	*(int*)((char*)task + 0xa8) = 0;
	*(int*)((char*)task + 0xac) = 0;
	*(int*)((char*)task + 0xb0) = 0;
}
