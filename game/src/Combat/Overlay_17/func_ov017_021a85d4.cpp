#include <globaldefs.h>

struct Struct_ov017_021a85d4 {
    char unknown_0_[0x24];
    int state_24_;
    char unknown_28_[0x10];
    unsigned short waitTime_38_;
};

// USA: SetItemTransferReceiveTaskState_ov017_021a85d4
extern "C" ARM void SetItemTransferReceiveTaskState_ov017_021a85d4(struct Struct_ov017_021a85d4* task, int state) {
    task->state_24_ = state;
    if (state == 5) {
        task->waitTime_38_ = 0x3c;
    }
}
