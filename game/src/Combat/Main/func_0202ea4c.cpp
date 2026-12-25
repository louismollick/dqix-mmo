#include <globaldefs.h>

struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; };

extern "C" void Vector3fix_Subtract(struct Struct_ov009_0218aa28* arg0, struct Struct_ov009_0218aa28* arg1, struct Struct_ov009_0218aa28* arg2);
extern "C" void Vector3fix_Normalize(struct Struct_ov009_0218aa28* arg0, struct Struct_ov009_0218aa28* arg1);
extern "C" int fix32_Atan2(int arg0, int arg1);
int fix32ReduceAngle0To2Pi(int angle);
struct Position_02028460_3;
extern "C" int Vector3fix_Distance(struct Position_02028460_3* arg0, struct Position_02028460_3* arg1);

struct Struct_0202ea4c {
    char unknown_0_[4];
    struct Struct_ov009_0218aa28 eye_4_;
    struct Struct_ov009_0218aa28 target_10_;
    char unknown_1c_[0x70 - 0x1c];
    int yaw_70_;
    int height_74_;
    int distance_78_;
};

// USA: ComputeCameraOrbit_0202ea4c
extern "C" ARM void ComputeCameraOrbit_0202ea4c(struct Struct_0202ea4c* camera) {
    struct Struct_ov009_0218aa28 direction;
    Vector3fix_Subtract(&camera->eye_4_, &camera->target_10_, &direction);
    direction.unknown_4_ = 0;
    Vector3fix_Normalize(&direction, &direction);
    camera->yaw_70_ = fix32ReduceAngle0To2Pi(fix32_Atan2(direction.unknown_0_, direction.unknown_8_));
    camera->height_74_ = camera->eye_4_.unknown_4_ - camera->target_10_.unknown_4_;
    camera->distance_78_ = Vector3fix_Distance((struct Position_02028460_3*)&camera->eye_4_, (struct Position_02028460_3*)&camera->target_10_);
}
