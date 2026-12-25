#include <globaldefs.h>

struct Struct_0204a170 {
    char unknown_0_[0x218];
    int keyControlMode_218_;
};

// USA: GetKeyControlledCameraMode_020a3570
extern "C" ARM int GetKeyControlledCameraMode_020a3570(struct Struct_0204a170* camera) {
    return camera->keyControlMode_218_;
}
