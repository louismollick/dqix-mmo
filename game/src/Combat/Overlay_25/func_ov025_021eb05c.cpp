#include <globaldefs.h>

struct Struct_ov025_021eb05c {
    char unknown_0_[0x582];
    unsigned char loadTaskCount_582_;
    char unknown_583_;
    unsigned short loadTaskIds_584_[8];
};

// USA: AddBACTLoadTask_ov025_021eb05c
extern "C" ARM void AddBACTLoadTask_ov025_021eb05c(struct Struct_ov025_021eb05c* arg0, int taskId) {
    if (taskId < 0) {
        return;
    }
    if (arg0->loadTaskCount_582_ < 8) {
        unsigned char var0 = arg0->loadTaskCount_582_;
        arg0->loadTaskCount_582_ = var0 + 1;
        arg0->loadTaskIds_584_[var0] = taskId;
    }
}
