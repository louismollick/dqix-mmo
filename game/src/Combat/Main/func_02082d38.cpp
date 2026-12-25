#include <globaldefs.h>

struct Struct_02082d38 {
    unsigned char unknown_0_[0x16];
};

struct Struct_02082828 {
    unsigned char attributeSusceptibilities_0_[0x16];
    unsigned char unknown_16_;
    unsigned char unknown_17_;
};

// USA: CopyAttributeSusceptibilities_02082d38
extern "C" ARM void CopyAttributeSusceptibilities_02082d38(struct Struct_02082828 *destination, struct Struct_02082828 *source) {
    *(struct Struct_02082d38*)destination->attributeSusceptibilities_0_ = *(struct Struct_02082d38*)source->attributeSusceptibilities_0_;
    destination->unknown_16_ = source->unknown_16_;
    destination->unknown_17_ = source->unknown_17_;
}
