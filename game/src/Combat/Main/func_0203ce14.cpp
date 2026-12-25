#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Struct_0203cdd8 { char unknown_0_[0x64]; int targetFacing_64_; };

ARM void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);
extern "C" void SetSpriteFacing_0203cdd8(struct Struct_0203cdd8* sprite, int angle);

// USA: SetSpriteTargetPosition_0203ce14
extern "C" ARM void SetSpriteTargetPosition_0203ce14(void* sprite, Vector3i* targetPosition) {
    char* spriteBytes = (char*)sprite;
    int distance = Vector3fix_Distance(targetPosition, (Vector3i*)(spriteBytes + 0x4));
    if (distance == 0) {
        return;
    }
    *(Vector3i*)(spriteBytes + 0x78) = *targetPosition;
    int flags = *(int*)(spriteBytes + 0x5c);
    flags |= 1;
    *(int*)(spriteBytes + 0x5c) = flags;
    if (flags & 4) {
        return;
    }
    Vector3i toTarget;
    Vector3fix_Subtract((Vector3i*)(spriteBytes + 0x78), (Vector3i*)(spriteBytes + 0x4), &toTarget);
    int inverseDistance = fix32_Divide(0x1000, distance);
    Vector3fixMultiplyScalar(&toTarget, inverseDistance, &toTarget);
    int angle = fix32_Atan2(toTarget.x, toTarget.z);
    SetSpriteFacing_0203cdd8((struct Struct_0203cdd8*)sprite, angle);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
