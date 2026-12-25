#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

struct Struct_020a212c {
    int motionType_0_;
    Vector3i currentPosition_4_;
    Vector3i goalPosition_10_;
};

struct Struct_020a212c_2 {
    char unknown_0_[0x10];
    Vector3i target_10_;
    char unknown_1c_[0x70 - 0x1c];
    Vector3i orbit_70_;
    char unknown_7c_[0x21c - 0x7c];
    short unknown_21c_;
    char unknown_21e_[2];
    Vector3i baseOrbit_220_;
    Vector3i targetOffset_22c_;
    int unknown_238_;
    int isTurningEnabled_23c_;
    int isZoneTurningEnabled_240_;
    unsigned char flags_244_;
    unsigned char stateFlags_245_;
    short homeAngle_246_;
    Struct_020a212c motion_248_;
    char unknown_264_[0x2c4 - 0x264];
    unsigned char zoomState_2c4_;
    char unknown_2c5_;
    short zoomFraction_2c6_;
};

extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" int GetCameraYaw_0202e7f0(void* camera);
int IsBrightnessTransitionActive(GameResources* resources);
int fix32SignedAngleDistance(int a, int b);
int fix32abs(int x);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void SetCameraYaw_0202e6a8(struct Camera_0202e6a8* camera, int yaw);
extern "C" void SetCameraHeight_0202e6c0(struct Struct_0202e6c0* camera, int height);
extern "C" void SetCameraDistance_0202e71c(struct Camera_0202e71c* camera, int distance);
extern "C" int IsCameraMotionActive_020a10a8(int* motion);
extern "C" void UpdateCameraMotion_020a0dec(struct Struct_0202ef14_2* motion);
extern "C" void SetCameraOrbitTarget_0202ec5c(char* camera, int* target);
void Vector3fixMultiplyScalar(const Vector3i* in, int scale, Vector3i* out);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void Vector3fix_Add(const Vector3i* arg0, const Vector3i* arg1, Vector3i* arg2);
extern "C" void Vector3fix_Subtract(const Vector3i* arg0, const Vector3i* arg1, Vector3i* arg2);
extern "C" int Vector3fix_Length(const Vector3i* arg0);
extern "C" int func_020a299c(struct Struct_020a212c_2* arg0, const Vector3i* arg1, const Object3D* arg2);
extern "C" void SetCameraOrbitFromEye_0202eab8(void* camera);
extern "C" void SetCameraOrbit_0202e5d8(void* camera, int angle, int height, int distance);

static inline int inline_02061c04_5(int arg0, int arg1) {
    return (int)(((long long)arg0 * arg1 + 0x800) >> 12);
}

// USA: UpdateFollowCameraOrbit_020a212c
extern "C" ARM void UpdateFollowCameraOrbit_020a212c(Struct_020a212c_2* camera, int isTurnInputRead) {
    GameState* gameState = GameState::GetInstance();
    GameObject* targetObject = gameState->GetGameObjectByIndex(camera->unknown_21c_);
    GameResources* gameResources = GetResources_0200fb8c((int*)gameState);
    int yaw = GetCameraYaw_0202e7f0(camera);
    int isLHeld = 0;
    int isRHeld = 0;
    if (isTurnInputRead) {
        isLHeld = g_keyManager.TestKeysHeld(0x200);
        isRHeld = g_keyManager.TestKeysHeld(0x100);
    }
    if (IsBrightnessTransitionActive(gameResources) || IsBrightnessOutsideValidRange((GameResources*)gameResources, false)) {
        isLHeld = 0;
        isRHeld = 0;
    }
    if (camera->flags_244_ & 2) {
        isLHeld = 0;
        isRHeld = 0;
    }
    if (camera->flags_244_ & 0x10) {
        isLHeld = 0;
        isRHeld = 0;
    }
    if (camera->isTurningEnabled_23c_ == 0) {
        isLHeld = 0;
        isRHeld = 0;
    }
    if (camera->isZoneTurningEnabled_240_ == 0) {
        isLHeld = 0;
        isRHeld = 0;
    }
    if (camera->stateFlags_245_ & 2) {
        if (isLHeld == 0 && isRHeld == 0 && yaw == camera->homeAngle_246_) {
            camera->stateFlags_245_ &= ~2;
        }
        isLHeld = 0;
        isRHeld = 0;
    }
    unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
    if (camera->stateFlags_245_ & 2) {
        int angleToHome = fix32SignedAngleDistance(yaw, camera->homeAngle_246_);
        int remainingAngle = fix32abs(angleToHome);
        int turnStep = (int)(4096.0f * (0.00225f * (float)deltaTime));
        if (turnStep > remainingAngle >> 1) {
            turnStep = remainingAngle >> 1;
        }
        if (remainingAngle < 0x28) {
            SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, camera->homeAngle_246_);
            camera->baseOrbit_220_.x = camera->homeAngle_246_;
        } else {
            if (angleToHome < 0) {
                turnStep = -turnStep;
            }
            int turnedYaw = fix32ReduceAngle0To2Pi(yaw + turnStep);
            SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, turnedYaw);
            camera->baseOrbit_220_.x = turnedYaw;
        }
    } else if (isRHeld && isLHeld) {
        camera->stateFlags_245_ |= 2;
        SetCameraHeight_0202e6c0((struct Struct_0202e6c0*)camera, camera->baseOrbit_220_.y);
        SetCameraDistance_0202e71c((struct Camera_0202e71c*)camera, camera->baseOrbit_220_.z);
    } else if (isLHeld) {
        yaw = fix32ReduceAngle0To2Pi(yaw + (int)(4096.0f * (0.0015f * (float)deltaTime)));
        if (yaw > 0xc91 && yaw < 0x57f7) {
            yaw = 0xc91;
        }
        SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, yaw);
        camera->baseOrbit_220_.x = yaw;
    } else if (isRHeld) {
        yaw = fix32ReduceAngle0To2Pi(yaw - (int)(4096.0f * (0.0015f * (float)deltaTime)));
        if (yaw > 0xc91 && yaw < 0x57f7) {
            yaw = 0x57f7;
        }
        SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, yaw);
        camera->baseOrbit_220_.x = yaw;
    }

    Vector3i focusPosition;
    int isPlaneBlended = 0;
    __clear(&focusPosition, 0xc);
    if (targetObject) {
        focusPosition = targetObject->obj3D_.position_;
        focusPosition.y += targetObject->obj3D_.GetHeight() / 2;
        Vector3fix_Add(&focusPosition, &camera->targetOffset_22c_, &focusPosition);
        Vector3i orbitTarget = focusPosition;
        if (IsCameraMotionActive_020a10a8(&camera->motion_248_.motionType_0_)) {
            camera->motion_248_.goalPosition_10_ = orbitTarget;
            UpdateCameraMotion_020a0dec((struct Struct_0202ef14_2*)&camera->motion_248_);
            orbitTarget = camera->motion_248_.currentPosition_4_;
        }
        SetCameraOrbitTarget_0202ec5c((char*)camera, (int*)&orbitTarget);
        isPlaneBlended = func_020a299c(camera, &focusPosition, &targetObject->obj3D_);
    }
    if (camera->stateFlags_245_ & 0x10) {
        Vector3fixMultiplyScalar(&camera->targetOffset_22c_, 0xccc, &camera->targetOffset_22c_);
        if (Vector3fix_Length(&camera->targetOffset_22c_) < 0x28) {
            camera->targetOffset_22c_.x = 0;
            camera->targetOffset_22c_.y = 0;
            camera->targetOffset_22c_.z = 0;
            camera->stateFlags_245_ &= ~0x10;
        }
    }
    if (camera->zoomState_2c4_ == 0) {
        return;
    }
    Vector3i orbit = camera->baseOrbit_220_;
    if (isPlaneBlended) {
        orbit = camera->orbit_70_;
    }
    int isZoomActive = 1;
    if (camera->zoomState_2c4_ == 1) {
        camera->zoomFraction_2c6_ += (0x1000 - camera->zoomFraction_2c6_) / 10;
    } else if (camera->zoomState_2c4_ == 2) {
        camera->zoomFraction_2c6_ += -camera->zoomFraction_2c6_ / 10;
        if (camera->zoomFraction_2c6_ < 0x28) {
            camera->zoomState_2c4_ = 0;
            SetCameraDistance_0202e71c((struct Camera_0202e71c*)camera, orbit.z);
            SetCameraHeight_0202e6c0((struct Struct_0202e6c0*)camera, orbit.y);
            isZoomActive = 0;
        }
    }
    if (isZoomActive == 0) {
        return;
    }
    if (isPlaneBlended) {
        Vector3i raisedTarget = camera->target_10_;
        raisedTarget.y = focusPosition.y + inline_02061c04_5(raisedTarget.y - focusPosition.y, 0x1000 - camera->zoomFraction_2c6_);
        SetCameraOrbitTarget_0202ec5c((char*)camera, (int*)&raisedTarget);
        SetCameraOrbitFromEye_0202eab8(camera);
        orbit = camera->orbit_70_;
    }
    if (camera->zoomFraction_2c6_ != 0) {
        Vector3i zoomedTarget = camera->target_10_;
        Vector3i objectCenter = targetObject->obj3D_.position_;
        objectCenter.y += targetObject->obj3D_.GetHeight() / 2;
        Vector3i centerOffset;
        Vector3fix_Subtract(&zoomedTarget, &objectCenter, &centerOffset);
        Vector3fixMultiplyScalar(&centerOffset, camera->zoomFraction_2c6_, &centerOffset);
        Vector3fix_Subtract(&zoomedTarget, &centerOffset, &zoomedTarget);
        SetCameraOrbitTarget_0202ec5c((char*)camera, (int*)&zoomedTarget);
    }
    int remainingZoom = 0x1000 - camera->zoomFraction_2c6_;
    SetCameraOrbit_0202e5d8(camera, orbit.x, inline_02061c04_5(orbit.y - 0x34cc, remainingZoom) + 0x34cc, inline_02061c04_5(orbit.z - 0x6000, remainingZoom) + 0x6000);
}
