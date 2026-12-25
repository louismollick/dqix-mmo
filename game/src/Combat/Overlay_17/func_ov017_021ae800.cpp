#include <globaldefs.h>
#include "Combat/LootPickupEvent.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

// USA: ResetFieldItemSpotPickupTask_ov017_021ae800
extern "C" ARM void ResetFieldItemSpotPickupTask_ov017_021ae800(Struct_ov017_021986fc* task) {
    ResetQueueNode_0204693c((QueueNode_0204693c*)task);
    task->type_0_ = 0x23;
    task->step_8_ = 0;
    task->stepTimer_a_ = 0;
    task->itemId_c_ = 0;
    task->spriteAllocator_2c_.ResetAllocatorPointer();
    {
        volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
        unsigned int layerBits = (*displayControl & 0x1f00) >> 8;
        *displayControl = (*displayControl & ~0x1f00) | ((layerBits | 0x10) << 8);
    }
    task->hostReply_9_ = 0;
}
