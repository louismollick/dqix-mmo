#include <globaldefs.h>

struct Struct_ov003_0217f218 { char unknown_0_[0xc]; void* pReception_c_; };

extern "C" void DrawInnReception2D_ov003_0216d468(void*);

// USA: DrawInnReceptionTask2D_ov003_0217f218
extern "C" ARM void DrawInnReceptionTask2D_ov003_0217f218(struct Struct_ov003_0217f218* task) {
    if (task->pReception_c_) {
        DrawInnReception2D_ov003_0216d468(task->pReception_c_);
    }
}
