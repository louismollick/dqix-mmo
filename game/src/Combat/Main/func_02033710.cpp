#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

int fix32ReduceAngle0To2Pi(int angle);
struct Struct_02033710;
struct Struct_02010604;
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);
int fix32SignedAngleDistance(int a, int b);
struct Vector3i;

extern char gRunAnimationName_020efa3c;

struct Struct_02033710_2 { int unknown_0_; int y_4_; int unknown_8_; };
struct Struct_02033710_3 { unsigned short unknown_0_0_ : 15; unsigned short isTurnAnimated_1_7_ : 1; };

struct Struct_020332ac_2 {
    char unknown_0_[0x14];
    char* pActiveAnimationRecord_14_;
    char unknown_18_[0x38];
    struct Struct_02033710_2 rotation_50_;
    char unknown_5c_[0x52];
    short targetFacing_ae_;
    short turnSpeed_b0_;
    char unknown_b2_[0xc];
    unsigned char motion_be_;
    char unknown_bf_[5];
    struct Struct_02033710_3 unknown_c4_;
};

// USA: UpdateGameObjectTurn_02033710
extern "C" ARM void UpdateGameObjectTurn_02033710(struct Struct_020332ac_2* object) {
    GameState* gameState = GameState::GetInstance();
    if (object->motion_be_ == 4 || object->motion_be_ == 6) {
        return;
    }
    unsigned int tickCount = gameState->GetTickCount();
    int maxTurn = object->turnSpeed_b0_ * (int)tickCount;
    struct Struct_02033710_2 rotation = object->rotation_50_;
    int turnAngle = fix32SignedAngleDistance(rotation.y_4_, object->targetFacing_ae_);
    int isFacingTarget = 1;
    if (turnAngle > 0) {
        if (turnAngle < maxTurn) {
            rotation.y_4_ = object->targetFacing_ae_;
        } else {
            rotation.y_4_ += maxTurn;
            isFacingTarget = 0;
        }
    } else if (turnAngle < 0) {
        int absTurnAngle = -turnAngle;
        if (absTurnAngle < maxTurn) {
            rotation.y_4_ = object->targetFacing_ae_;
        } else {
            rotation.y_4_ -= maxTurn;
            isFacingTarget = 0;
        }
    }
    rotation.y_4_ = fix32ReduceAngle0To2Pi(rotation.y_4_);
    *(Vector3i*)((int*)&object->rotation_50_) = *(Vector3i const*)((int*)&rotation);
    if (isFacingTarget) {
        if (object->unknown_c4_.isTurnAnimated_1_7_) {
            if (!((Object3D*)((struct Struct_02033710*)object))->IsTransitioningAnimations()) {
                object->unknown_c4_.isTurnAnimated_1_7_ = 0;
                if (object->motion_be_ == 0) {
                    if (object->pActiveAnimationRecord_14_ != NULL) {
                        if (strcmp(object->pActiveAnimationRecord_14_, &gRunAnimationName_020efa3c) == 0) {
                            SetMotion_02033b88((struct Struct_02010604*)object, 0);
                        }
                    }
                }
            }
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
