#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/StringList.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);
struct StringTable_0201099c_14;

// USA: ResetGrottoPopupTask_ov017_021beba4
extern "C" ARM void ResetGrottoPopupTask_ov017_021beba4(char* task) {
	ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
	task[0] = 0x34;
	for (int i = 0; i < 0xb; i++) {
		*(int*)(task + i * 4 + 0x8) = -1;
	}
	task[0x34] = 0;
	*(int*)(task + 0x38) = 0;
	*(int*)(task + 0x40) = -1;
	((SafeAllocator*)(task + 0x44))->ResetAllocatorPointer();
	((StringList*)((struct StringTable_0201099c_14*)(task + 0x58)))->Reset();
}
