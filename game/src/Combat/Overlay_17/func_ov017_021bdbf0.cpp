#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: ResetWingsAndHaloTask_ov017_021bdbf0
extern "C" ARM void ResetWingsAndHaloTask_ov017_021bdbf0(unsigned char* node) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)node);
    node[0x0] = 0x32;
    node[0x10] = 0;
    node[0x11] = 1;
    for (int i = 0; i < 4; i++) {
        *(short*)(node + i * 2 + 8) = -1;
    }
}
