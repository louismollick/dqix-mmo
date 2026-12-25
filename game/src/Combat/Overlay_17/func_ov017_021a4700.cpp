#include <globaldefs.h>

struct Struct_ov009_0218aa28 { int unknown_0_, unknown_4_, unknown_8_; };
extern "C" void Vector3fix_Subtract(struct Struct_ov009_0218aa28* arg0, struct Struct_ov009_0218aa28* arg1, struct Struct_ov009_0218aa28* arg2);
extern "C" void Vector3fix_Normalize(struct Struct_ov009_0218aa28* arg0, struct Struct_ov009_0218aa28* arg1);
extern "C" int fix32_Atan2(int arg0, int arg1);
int fix32SignedAngleDistance(int a, int b);

// USA: GetAngleToTarget_ov017_021a4700
extern "C" ARM short GetAngleToTarget_ov017_021a4700(struct Struct_ov009_0218aa28* position, int facing, struct Struct_ov009_0218aa28* targetPosition) {
    struct Struct_ov009_0218aa28 direction;
    Vector3fix_Subtract(targetPosition, position, &direction);
    Vector3fix_Normalize(&direction, &direction);
    int bearing = fix32_Atan2(direction.unknown_0_, direction.unknown_8_);
    return (short)fix32SignedAngleDistance(facing, bearing);
}
