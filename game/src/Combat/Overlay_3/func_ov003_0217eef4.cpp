// KEEP-NAME
// USA: CopyCompanionCreationTaskToVRAM_ov003_0217eef4
#include <globaldefs.h>

struct Struct_ov003_0217eef4 {
    unsigned char unknown_0_[0x1c];
    void* pCompanionCreationMenu_1c_;
};

extern "C" void func_ov009_02184ca4(void*);

extern "C" ARM void CopyCompanionCreationTaskToVRAM_ov003_0217eef4(Struct_ov003_0217eef4* task) {
    if (task->pCompanionCreationMenu_1c_) {
        func_ov009_02184ca4(task->pCompanionCreationMenu_1c_);
    }
}
