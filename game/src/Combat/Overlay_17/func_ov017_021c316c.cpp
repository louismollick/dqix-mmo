#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_02192700_2 {
    unsigned char type_0_;
    unsigned char unknown_1_[7];
    unsigned char step_8_;
    unsigned char partyMemberIndex_9_;
};

// USA: ResetPartyMemberMessageTask_ov017_021c316c
extern "C" ARM void ResetPartyMemberMessageTask_ov017_021c316c(Struct_ov017_02192700_2* task, int partyMemberIndex) {
    ResetQueueNode_0204693c((QueueNode_0204693c*)task);
    task->type_0_ = 0x47;
    task->step_8_ = 0;
    task->partyMemberIndex_9_ = (unsigned char)partyMemberIndex;
}
