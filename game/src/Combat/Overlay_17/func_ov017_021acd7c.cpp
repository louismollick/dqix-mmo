#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);
extern "C" void InitChoiceList_0205c790(char* choiceList);

#if defined(jpn)
#define TAIL_OFFSET 0x20c
#else
#define TAIL_OFFSET 0x27c
#endif

// USA: ResetTeleportTask_ov017_021acd7c
extern "C" ARM void ResetTeleportTask_ov017_021acd7c(char* task) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
    task[0] = 1;
    ((SafeAllocator*)(task + 0x8))->ResetAllocatorPointer();
    task[0x1c] = 0;
    task[0x1d] = 0;
    task[TAIL_OFFSET + 0] = 0;
    task[TAIL_OFFSET + 1] = 0;
    task[TAIL_OFFSET + 2] = 0;
    task[0x1e] = 0;
    task[0x1f] = 0;
    task[TAIL_OFFSET + 4] = 0;
    task[TAIL_OFFSET + 3] = 0;
    *(short*)(task + 0x40) = -1;
    task[TAIL_OFFSET + 5] = 0;
    task[TAIL_OFFSET + 6] = 0;
    *(int*)(task + 0x20) = 0;
    *(int*)(task + 0x24) = 0;
    *(int*)(task + 0x28) = 0;
    VectorizedMemset(task + 0x2c, 0, 0x14);
    InitChoiceList_0205c790(task + 0x44);
}
