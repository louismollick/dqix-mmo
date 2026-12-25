#include <globaldefs.h>

#include "Graphics/Vector.h"
#include "Input/Input.h"

struct Camera_0202e6a8;
struct Struct_0202ea4c;
struct Struct_ov009_0218aa28;

struct Struct_0202e6c0 {
    int unknown_0_;
    Vector3fix eye_4_;
    Vector3fix target_10_;
    char unknown_1c_[0x70 - 0x1C];
    fix32_t unknown_70_;
    fix32_t unknown_74_;
    fix32_t unknown_78_;
    char unknown_7c_[0x218 - 0x7C];
    int keyControlMode_218_;
};

extern "C" void func_0202e784(struct Camera_0202e6a8* arg0, int arg1);
extern "C" int GetCameraDistance_0202e800(void* camera);
extern "C" int func_0202e7f8(void* arg0);
extern "C" void SetCameraHeight_0202e6c0(struct Struct_0202e6c0* camera, int height);
extern "C" void func_0202e9f4(void* arg0, struct Struct_ov009_0218aa28* arg1);
extern "C" void ComputeCameraOrbit_0202ea4c(struct Struct_0202ea4c* camera);
extern "C" void func_0202e858(void* arg0, int arg1);
extern "C" void SetCameraOrbitTarget_0202ec5c(char* camera, int* target);

static inline fix32_t inline_02061c04_5(fix32_t arg0, fix32_t arg1) {
    return (fix32_t)(((int64_t)arg0 * arg1 + 0x800) >> 12);
}

static inline void inline_020a2d14(struct Struct_0202e6c0* arg0, const Vector3fix* arg1, const Vector3fix* arg2) {
    arg0->target_10_ = *arg1;
    ComputeCameraOrbit_0202ea4c((struct Struct_0202ea4c*)arg0);
    arg0->eye_4_ = *arg2;
}

// USA: UpdateKeyControlledCamera_020a2d14
extern "C" ARM void UpdateKeyControlledCamera_020a2d14(struct Struct_0202e6c0* camera) {
    int isAHeld;
    int isBHeld;
    int isXHeld;
    int isYHeld;
    int isLHeld;
    int isRHeld;
    int isUpHeld;
    int isDownHeld;
    int isLeftHeld;
    int isRightHeld;
    int isStartHeld;
    float speedScale;
    float distanceScale;
    int isDirectionHeld;
    fix32_t moveAngle;

    if (camera->keyControlMode_218_ == 0) {
        return;
    }

    Vector3fix target = camera->target_10_;
    isAHeld = g_keyManager.TestKeysHeld(1);
    isBHeld = g_keyManager.TestKeysHeld(2);
    isXHeld = g_keyManager.TestKeysHeld(0x400);
    isYHeld = g_keyManager.TestKeysHeld(0x800);
    isLHeld = g_keyManager.TestKeysHeld(0x200);
    isRHeld = g_keyManager.TestKeysHeld(0x100);
    isUpHeld = g_keyManager.TestKeysHeld(0x40);
    isDownHeld = g_keyManager.TestKeysHeld(0x80);
    isLeftHeld = g_keyManager.TestKeysHeld(0x20);
    isRightHeld = g_keyManager.TestKeysHeld(0x10);
    isStartHeld = g_keyManager.TestKeysHeld(8);
    speedScale = 1.0f;
    if (isStartHeld) {
        speedScale = 0.1f;
    }

    if (camera->keyControlMode_218_ == 2 && isXHeld == 0 && isYHeld == 0) {
        return;
    }

    if ((camera->keyControlMode_218_ == 1 && isRHeld == 0 && camera->keyControlMode_218_ == 1 && isLHeld == 0) || (camera->keyControlMode_218_ == 2 && isYHeld == 0)) {
        if (isLeftHeld) {
            func_0202e784((struct Camera_0202e6a8*)camera, -(int)(4096.0f * (0.05f * speedScale)));
        }
        if (isRightHeld) {
            func_0202e784((struct Camera_0202e6a8*)camera, (int)(4096.0f * (0.05f * speedScale)));
        }
        if (isUpHeld) {
            fix32_t distance = GetCameraDistance_0202e800(camera);
            fix32_t height = func_0202e7f8(camera);
            fix32_t heightSquared = inline_02061c04_5(height, height);
            fix32_t distanceSquared = inline_02061c04_5(distance, distance);
            fix32_t horizontalDistance = fix32_Sqrt(distanceSquared - heightSquared);
            Vector3fix orbitOffset = {horizontalDistance, height, 0};
            Matrix4x3 tiltRotation = RotationMatrixZ((int)(178.72223f * speedScale));
            Mat4x3_ApplyToVector(&orbitOffset, &tiltRotation, &orbitOffset);
            SetCameraHeight_0202e6c0(camera, orbitOffset.y);
        }
        if (isDownHeld) {
            fix32_t distance = GetCameraDistance_0202e800(camera);
            fix32_t height = func_0202e7f8(camera);
            fix32_t heightSquared = inline_02061c04_5(height, height);
            fix32_t distanceSquared = inline_02061c04_5(distance, distance);
            fix32_t horizontalDistance = fix32_Sqrt(distanceSquared - heightSquared);
            Vector3fix orbitOffset = {horizontalDistance, height, 0};
            Matrix4x3 tiltRotation = RotationMatrixZ(fix32ReduceAngle0To2Pi((int)(-178.72223f * speedScale)));
            Mat4x3_ApplyToVector(&orbitOffset, &tiltRotation, &orbitOffset);
            SetCameraHeight_0202e6c0(camera, orbitOffset.y);
        }
    }

    distanceScale = (float)GetCameraDistance_0202e800(camera) / 10.0f / 4096.0f;
    isDirectionHeld = 0;

    if ((camera->keyControlMode_218_ == 1 && isRHeld) || (camera->keyControlMode_218_ == 2 && isYHeld)) {
        Vector3fix moveOffset;
        func_0202e9f4(camera, (struct Struct_ov009_0218aa28*)&moveOffset);
        moveOffset.y = 0;
        Vector3fix_Normalize(&moveOffset, &moveOffset);
        Vector3fixMultiplyScalar(&moveOffset, (int)(4096.0f * (0.2f * speedScale * distanceScale)), &moveOffset);
        moveAngle = 0;
        if (isUpHeld && isLeftHeld) {
            moveAngle = 0xC91;
            isDirectionHeld = 1;
        } else if (isUpHeld && isRightHeld) {
            moveAngle = 0x57F7;
            isDirectionHeld = 1;
        } else if (isDownHeld && isLeftHeld) {
            moveAngle = 0x25B3;
            isDirectionHeld = 1;
        } else if (isDownHeld && isRightHeld) {
            moveAngle = 0x3ED5;
            isDirectionHeld = 1;
        } else if (isUpHeld) {
            isDirectionHeld = 1;
        } else if (isDownHeld) {
            moveAngle = 0x3244;
            isDirectionHeld = 1;
        } else if (isLeftHeld) {
            moveAngle = 0x1922;
            isDirectionHeld = 1;
        } else if (isRightHeld) {
            moveAngle = 0x4B66;
            isDirectionHeld = 1;
        }
        if (isDirectionHeld) {
            Matrix4x3 moveRotation = RotationMatrixY(moveAngle);
            Mat4x3_ApplyToVector(&moveOffset, &moveRotation, &moveOffset);
            Vector3fix_Add(&target, &moveOffset, &target);
        }
    }

    if (camera->keyControlMode_218_ == 1 && isLHeld) {
        Vector3fix moveOffset;
        Vector3fix lookTarget = target;
        int isHeightChanged;
        fix32_t verticalStep;
        func_0202e9f4(camera, (struct Struct_ov009_0218aa28*)&moveOffset);
        moveOffset.y = 0;
        Vector3fix_Normalize(&moveOffset, &moveOffset);
        Vector3fixMultiplyScalar(&moveOffset, (int)(4096.0f * (0.2f * speedScale * distanceScale)), &moveOffset);
        moveAngle = 0;
        if (isUpHeld && isLeftHeld) {
            moveAngle = 0xC91;
            isDirectionHeld = 1;
        } else if (isUpHeld && isRightHeld) {
            moveAngle = 0x57F7;
            isDirectionHeld = 1;
        } else if (isDownHeld && isLeftHeld) {
            moveAngle = 0x25B3;
            isDirectionHeld = 1;
        } else if (isDownHeld && isRightHeld) {
            moveAngle = 0x3ED5;
            isDirectionHeld = 1;
        } else if (isUpHeld) {
            isDirectionHeld = 1;
        } else if (isDownHeld) {
            moveAngle = 0x3244;
            isDirectionHeld = 1;
        } else if (isLeftHeld) {
            moveAngle = 0x1922;
            isDirectionHeld = 1;
        } else if (isRightHeld) {
            moveAngle = 0x4B66;
            isDirectionHeld = 1;
        }
        if (isDirectionHeld) {
            Matrix4x3 moveRotation = RotationMatrixY(moveAngle);
            Mat4x3_ApplyToVector(&moveOffset, &moveRotation, &moveOffset);
            Vector3fix_Add(&lookTarget, &moveOffset, &lookTarget);
            inline_020a2d14(camera, &lookTarget, &camera->eye_4_);
            return;
        }
        isHeightChanged = 0;
        verticalStep = (int)(4096.0f * (0.2f * speedScale * distanceScale));
        if (isXHeld) {
            lookTarget.y += verticalStep;
            isHeightChanged = 1;
        }
        if (isYHeld) {
            lookTarget.y -= verticalStep;
            isHeightChanged = 1;
        }
        if (isHeightChanged) {
            inline_020a2d14(camera, &lookTarget, &camera->eye_4_);
            return;
        }
    }

    if (camera->keyControlMode_218_ == 1) {
        fix32_t distanceStep = (int)(4096.0f * (0.3f * speedScale * distanceScale));
        if (isAHeld) {
            func_0202e858(camera, distanceStep);
        }
        if (isBHeld) {
            func_0202e858(camera, -distanceStep);
        }
    }

    if (camera->keyControlMode_218_ == 1) {
        fix32_t verticalStep = (int)(4096.0f * (0.2f * speedScale * distanceScale));
        if (isXHeld) {
            target.y += verticalStep;
        }
        if (isYHeld) {
            target.y -= verticalStep;
        }
    }

    if (camera->keyControlMode_218_ == 2 && isDirectionHeld == 0) {
        fix32_t verticalStep = (int)(4096.0f * (0.2f * speedScale * distanceScale));
        fix32_t distanceStep = (int)(4096.0f * (0.3f * speedScale * distanceScale));
        if (isYHeld && isRHeld) {
            target.y += verticalStep;
        } else if (isYHeld && isLHeld) {
            target.y -= verticalStep;
        } else if (isRHeld) {
            func_0202e858(camera, distanceStep);
        } else if (isLHeld) {
            func_0202e858(camera, -distanceStep);
        }
    }

    SetCameraOrbitTarget_0202ec5c((char*)camera, (int*)&target);
}
