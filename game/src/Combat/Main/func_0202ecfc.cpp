#include <globaldefs.h>

struct Struct_0202ecfc {
    char unknown_0_[0x168];
    unsigned int flags_168_;
};

// USA: DisableCameraTransform_0202ecfc
extern "C" ARM void DisableCameraTransform_0202ecfc(struct Struct_0202ecfc* camera) {
    camera->flags_168_ &= ~0x1;
}
