#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct VocationLevelTask_020e3b8c_2 {
    unsigned char type_0_;    // 0
    unsigned char unknown_1_[7];   // 1..7
    unsigned char isSentToOtherConsoles_8_;     // 8
    unsigned char memberIndex_9_;     // 9
    unsigned short level_a_;   // 0xa
    int vocation_c_;              // 0xc
    int experience_10_;             // 0x10
    int loadTaskIds_14_[2];         // 0x14, 0x18
    int step_1c_;             // 0x1c
    int flags_20_;             // 0x20
    unsigned char isFullRestore_24_;   // 0x24
};

// USA: ResetVocationLevelTask_020e3c34
extern "C" ARM void ResetVocationLevelTask_020e3c34(VocationLevelTask_020e3b8c_2* task) {
    int i;
    ResetQueueNode_0204693c((QueueNode_0204693c*)task);
    task->type_0_ = 0x4d;
    task->step_1c_ = 0;
    task->flags_20_ = 0;
    for (i = 0; i < 2; i++) {
        task->loadTaskIds_14_[i] = -1;
    }
    task->isSentToOtherConsoles_8_ = 0;
    task->memberIndex_9_ = 0;
    task->level_a_ = 0;
    task->vocation_c_ = 0;
    task->experience_10_ = 0;
    task->isFullRestore_24_ = 1;
}
