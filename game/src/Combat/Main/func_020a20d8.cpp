#include <globaldefs.h>

extern "C" void UpdateKeyControlledCamera_020a2d14(void* camera);
extern "C" void func_020a20f0(void* arg0);

// USA: UpdateFollowCamera_020a20d8
extern "C" ARM void UpdateFollowCamera_020a20d8(void* camera) {
    UpdateKeyControlledCamera_020a2d14(camera);
    func_020a20f0(camera);
}
