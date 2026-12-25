#include <globaldefs.h>

struct Struct_020c20d4 {
    int x_0_;
    int y_4_;
    int z_8_;
};

// USA: func_020c2df8
extern "C" ARM int Vector3fix_InnerProduct(struct Struct_020c20d4* arg0, struct Struct_020c20d4* arg1) {
    long long var0 = (long long)arg0->x_0_ * arg1->x_0_ + (long long)arg0->y_4_ * arg1->y_4_ + (long long)arg0->z_8_ * arg1->z_8_;
    return (int)((var0 + 0x800) >> 12);
}
