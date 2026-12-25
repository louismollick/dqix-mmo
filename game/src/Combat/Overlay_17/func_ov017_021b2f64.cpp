#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

struct Struct_ov017_021b2f64 {
    unsigned char unknown_0_[0x10];
    int loadTaskIds_10_[14];
};

// USA: ResetPartyMemberModelLoadTask_ov017_021b2f64
extern "C" ARM void ResetPartyMemberModelLoadTask_ov017_021b2f64(unsigned char* task) {
    ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
    task[0] = 0x13;
    *(short*)(task + 8) = 0x13 - 0x14;
    task[0xa] = 0;
    task[0xb] = 0;
    *(int*)(task + 0xc) = 0;
    Struct_ov017_021b2f64* node = (Struct_ov017_021b2f64*)task;
    for (int i = 0; i < 14; i++) {
        node->loadTaskIds_10_[i] = 0x13 - 0x14;
    }
}
