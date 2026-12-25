#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c { signed char type_0_, isFinished_1_, isQueued_2_, isRunning_3_; };
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

// USA: ResetSafePassageTask_ov017_021c2b28
extern "C" ARM void ResetSafePassageTask_ov017_021c2b28(void* task, unsigned char mode, unsigned char casterIndex) {
    unsigned char* taskBytes = (unsigned char*)task;
    ResetQueueNode_0204693c((QueueNode_0204693c*)taskBytes);
    taskBytes[0] = 0x46;
    ((SafeAllocator*)(taskBytes + 8))->ResetAllocatorPointer();
    taskBytes[0x8c] = 0;
    taskBytes[0x8d] = 0;
    *(int*)(taskBytes + 0x90) = 0;
    taskBytes[0x96] = 0;
    taskBytes[0x94] = mode;
    taskBytes[0x95] = casterIndex;
}
