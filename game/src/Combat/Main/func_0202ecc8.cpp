#include <globaldefs.h>

struct Struct_0202ecc8 {
    unsigned int unknown_0_[12];
};

struct Struct_0202ecc8_2 {
    char unknown_0_[0xf0];
    struct Struct_0202ecc8 transform_f0_;
};

// USA: SetCameraTransform_0202ecc8
extern "C" ARM void SetCameraTransform_0202ecc8(struct Struct_0202ecc8_2* camera, struct Struct_0202ecc8* transform) {
    camera->transform_f0_ = *transform;
}
