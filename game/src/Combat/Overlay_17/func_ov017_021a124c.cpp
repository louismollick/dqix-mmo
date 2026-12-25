#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: ResetEquipMenuTask_ov017_021a124c
extern "C" ARM void ResetEquipMenuTask_ov017_021a124c(unsigned char* task) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
    task[0] = 2;
    ((SafeAllocator*)(task + 8))->ResetAllocatorPointer();
    *(int*)(task + 0x1c) = 0;
    task[0x20] = 2;
    task[0x21] = 0;
    task[0x22] = 0;
}
