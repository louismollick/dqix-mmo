#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_020a0e4c {
    int motionType_0_;
    Vector3i currentValue_4_;
    Vector3i targetValue_10_;
    int speed_1c_;
    int maxSpeed_20_;
    int acceleration_24_;
};

// USA: UpdateAcceleratedCameraMotion_020a0e4c
extern "C" ARM void UpdateAcceleratedCameraMotion_020a0e4c(struct Struct_020a0e4c* motion) {
    float deltaSeconds = (float)GameState::GetInstance()->GetEffectiveDeltaTime() / 1000.0f;
    int speedStep = (int)(motion->acceleration_24_ * deltaSeconds);
    int moveStep = (int)(motion->speed_1c_ * deltaSeconds);

    Vector3i direction;
    Vector3fix_Subtract(&motion->targetValue_10_, &motion->currentValue_4_, &direction);
    Vector3fix_Normalize(&direction, &direction);
    int distance = Vector3fix_Distance(&motion->targetValue_10_, &motion->currentValue_4_);

    float moveStepFloat = (float)moveStep / 4096.0f;
    float moveStepSquared = moveStepFloat * moveStepFloat;
    float speedStepFloat = (float)speedStep / 4096.0f;
    float doubleSpeedStep = 2.0f * speedStepFloat;
    float brakingDistance = moveStepSquared / doubleSpeedStep;

    if (distance < speedStep) {
        motion->currentValue_4_ = motion->targetValue_10_;
        motion->motionType_0_ = 0;
    } else if ((int)(4096.0f * brakingDistance) < distance + 0x199) {
        int raisedStep = moveStep + speedStep;
        int raisedSpeed = (int)(raisedStep / deltaSeconds);
        motion->speed_1c_ = raisedSpeed;
        int maxSpeed = motion->maxSpeed_20_;
        if (maxSpeed < raisedSpeed) {
            motion->speed_1c_ = maxSpeed;
            raisedStep = (int)(maxSpeed * deltaSeconds);
        }
        Vector3i accelerationOffset;
        Vector3fixMultiplyScalar(&direction, raisedStep, &accelerationOffset);
        Vector3fix_Add(&motion->currentValue_4_, &accelerationOffset, &motion->currentValue_4_);
    } else {
        int loweredStep = moveStep - speedStep;
        int halfDistance = distance / 2;
        if (loweredStep > halfDistance) {
            loweredStep = halfDistance;
        }
        motion->speed_1c_ = (int)(loweredStep / deltaSeconds);
        if (loweredStep < speedStep) {
            motion->currentValue_4_ = motion->targetValue_10_;
            motion->motionType_0_ = 0;
        } else {
            Vector3i brakingOffset;
            Vector3fixMultiplyScalar(&direction, loweredStep, &brakingOffset);
            Vector3fix_Add(&motion->currentValue_4_, &brakingOffset, &motion->currentValue_4_);
        }
    }
}
