#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
ARM void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct NPCSprite_0203fc5c {
    char unknown_0_[0x40];
    float animationSpeed_40_;
};
extern "C" ARM int SetNPCSpriteAnimationSpeed_0203fc5c(struct NPCSprite_0203fc5c* sprite, float speed);

extern "C" double _dflt(int);

struct Struct_0203c818 {
    char unknown_0_[4];
    Vector3i position_4_;
    char unknown_10_[0x4c];
    int flags_5c_;
    char unknown_60_[0x18];
    Vector3i targetPosition_78_;
    char unknown_84_[8];
    int moveSpeed_8c_;
};

// USA: MoveNPCSpriteTowardTarget_0203c960
extern "C" ARM void MoveNPCSpriteTowardTarget_0203c960(struct Struct_0203c818* sprite) {
    Vector3i toTarget;
    Vector3fix_Subtract(&sprite->targetPosition_78_, &sprite->position_4_, &toTarget);
    int distance = Vector3fix_Length(&toTarget);
    if (sprite->moveSpeed_8c_ < distance) {
        int scale = fix32_Divide(sprite->moveSpeed_8c_, distance);
        Vector3fixMultiplyScalar(&toTarget, scale, &toTarget);
        Vector3i newPosition;
        Vector3fix_Add(&sprite->position_4_, &toTarget, &newPosition);
        sprite->position_4_ = newPosition;
        double moveSpeed = _dflt(sprite->moveSpeed_8c_);
        float animationSpeed = (float)(moveSpeed / 0.03 / 4096.0);
        SetNPCSpriteAnimationSpeed_0203fc5c((struct NPCSprite_0203fc5c*)sprite, animationSpeed);
        return;
    }
    sprite->position_4_ = sprite->targetPosition_78_;
    sprite->flags_5c_ &= ~1;
}
