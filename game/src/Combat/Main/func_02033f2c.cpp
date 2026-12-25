#include <globaldefs.h>

struct Struct_02033f2c {
    char unknown_0_[0xe0];
    unsigned char unknown_e0_;
};

// USA: ClearWallCollision_02033f2c
extern "C" ARM void ClearWallCollision_02033f2c(struct Struct_02033f2c* object) {
    object->unknown_e0_ &= ~0x40;
    object->unknown_e0_ &= ~0x80;
}
