#include <globaldefs.h>

#if defined(jpn)
#define func_020ca528 func_020cbff4
#endif

struct Struct_020c189c { int x_0_; int y_4_; int z_8_; };

struct Struct_020c189c_2 {
    struct Struct_020c189c xAxis_0_;
    struct Struct_020c189c yAxis_c_;
    struct Struct_020c189c zAxis_18_;
    struct Struct_020c189c translation_24_;
};

extern "C" void func_020ca528(struct Struct_020c189c_2* arg0, struct Struct_020c189c_2* arg1);

// USA: func_020c189c
extern "C" ARM void Mat4x3_ApplyTranslation(struct Struct_020c189c_2* arg0, struct Struct_020c189c_2* arg1, int arg2, int arg3, int arg4) {
    if (arg0 != arg1) func_020ca528(arg0, arg1);
    arg1->translation_24_.x_0_ = arg0->translation_24_.x_0_ + (int)(((long long)arg2 * arg0->xAxis_0_.x_0_ + (long long)arg3 * arg0->yAxis_c_.x_0_ + (long long)arg4 * arg0->zAxis_18_.x_0_) >> 12);
    arg1->translation_24_.y_4_ = arg0->translation_24_.y_4_ + (int)(((long long)arg2 * arg0->xAxis_0_.y_4_ + (long long)arg3 * arg0->yAxis_c_.y_4_ + (long long)arg4 * arg0->zAxis_18_.y_4_) >> 12);
    arg1->translation_24_.z_8_ = arg0->translation_24_.z_8_ + (int)(((long long)arg2 * arg0->xAxis_0_.z_8_ + (long long)arg3 * arg0->yAxis_c_.z_8_ + (long long)arg4 * arg0->zAxis_18_.z_8_) >> 12);
}
