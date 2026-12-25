#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov003_0217f230 { char unknown_0_[0xc]; void* pReception_c_; };

extern "C" void DrawInnReception3D_ov003_0216d5f0(void*);

// USA: DrawInnReceptionTask3D_ov003_0217f230
extern "C" ARM void DrawInnReceptionTask3D_ov003_0217f230(struct Struct_ov003_0217f230* task) {
    if (task->pReception_c_) {
        DrawInnReception3D_ov003_0216d5f0(task->pReception_c_);
    }
}
