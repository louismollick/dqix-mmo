#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: InitBattleRecordsTask_ov017_021c0760
extern "C" ARM void InitBattleRecordsTask_ov017_021c0760(unsigned char* task, unsigned char isOpenedFromField) {
	ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
	task[0] = 0x29;
	task[0xbc] = isOpenedFromField;
	*(int*)(task + 0x20) = 0;
	task[0x24] = 0;
	*(int*)(task + 0x1c) = 0;
	((SafeAllocator*)(task + 0x8))->ResetAllocatorPointer();
	if (task[0xbc] == 0) {
		return;
	}
	task[0x25] = 0;
	task[0x26] = 0;
	*(short*)(task + 0x28) = -1;
	*(short*)(task + 0x2a) = -1;
	*(short*)(task + 0xa8) = 0;
	*(int*)(task + 0xac) = 0;
	*(int*)(task + 0xb0) = 0;
	*(int*)(task + 0xb4) = 0;
	*(int*)(task + 0xb8) = 0;
}
