#include <globaldefs.h>

struct Struct_0202e5d8_2 {
    int x_0_;
    int y_4_;
    int z_8_;
};

struct Struct_0202e5d8_3 {
    struct Struct_0202e5d8_2 xAxis_0_;
    struct Struct_0202e5d8_2 yAxis_c_;
    struct Struct_0202e5d8_2 zAxis_18_;
    struct Struct_0202e5d8_2 translation_24_;
};

// USA: func_020c2034
extern "C" ARM void Mat4x3_ApplyToVector(struct Struct_0202e5d8_2* arg0, struct Struct_0202e5d8_3* arg1, struct Struct_0202e5d8_2* arg2) {
    int var0 = arg0->y_4_;
    int var1 = arg0->x_0_;
    int var2 = arg0->z_8_;
    arg2->x_0_ = (int)(((long long)var1 * arg1->xAxis_0_.x_0_ + (long long)var0 * arg1->yAxis_c_.x_0_ + (long long)var2 * arg1->zAxis_18_.x_0_) >> 12);
    arg2->x_0_ += arg1->translation_24_.x_0_;
    arg2->y_4_ = (int)(((long long)var1 * arg1->xAxis_0_.y_4_ + (long long)var0 * arg1->yAxis_c_.y_4_ + (long long)var2 * arg1->zAxis_18_.y_4_) >> 12);
    arg2->y_4_ += arg1->translation_24_.y_4_;
    arg2->z_8_ = (int)(((long long)var1 * arg1->xAxis_0_.z_8_ + (long long)var0 * arg1->yAxis_c_.z_8_ + (long long)var2 * arg1->zAxis_18_.z_8_) >> 12);
    arg2->z_8_ += arg1->translation_24_.z_8_;
}
