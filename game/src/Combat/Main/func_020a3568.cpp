#include <globaldefs.h>

struct KeyControlledCamera_020a3568 {
    char unknown_0_[0x218];
    int keyControlMode_218_;
};

// USA: SetKeyControlledCameraMode_020a3568
extern "C" ARM void SetKeyControlledCameraMode_020a3568(struct KeyControlledCamera_020a3568* camera, int mode) {
    camera->keyControlMode_218_ = mode;
}
