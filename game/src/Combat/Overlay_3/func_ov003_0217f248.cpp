#include <globaldefs.h>

struct Struct_ov003_0217f248 { char unknown_0_[0xc]; void* pReception_c_; };

extern "C" void CopyInnReceptionToVRAM_ov003_0216d53c(void*);

// USA: CopyInnReceptionTaskToVRAM_ov003_0217f248
extern "C" ARM void CopyInnReceptionTaskToVRAM_ov003_0217f248(struct Struct_ov003_0217f248* task) {
    if (task->pReception_c_) {
        CopyInnReceptionToVRAM_ov003_0216d53c(task->pReception_c_);
    }
}
