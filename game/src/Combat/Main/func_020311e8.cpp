#include <globaldefs.h>

struct Struct_020311e8 {
    int x_0_;
    int y_4_;
    int z_8_;
};

// USA: SetVector3fixComponents_020311e8
extern "C" ARM void SetVector3fixComponents_020311e8(Struct_020311e8* vec, int x, int y, int z) {
    vec->x_0_ = x;
    vec->y_4_ = y;
    vec->z_8_ = z;
}
