#include <globaldefs.h>

// USA: ResetActionContext_ov002_021536e0
extern "C" ARM void ResetActionContext_ov002_021536e0(void* actionContext) {
    *(int*)((char*)actionContext + 0x0) = 0x0;
}
