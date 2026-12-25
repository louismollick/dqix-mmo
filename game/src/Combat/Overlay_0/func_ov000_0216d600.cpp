#include <globaldefs.h>
#include "NitroSDK/Matrix.h"

struct Struct_ov000_0216d368 : Vector3i {};
struct Struct_0202df68 {
    unsigned int unknown_0_;
    Vector3i eye_4_;
    Vector3i target_10_;
    unsigned char unknown_1c_[0x220 - 0x1c];
    unsigned char shotMode_220_;
    unsigned char unknown_221_[7];
    int partyLineupWidth_228_, partyLineupHeight_22c_, enemyLineupWidth_230_, enemyLineupHeight_234_;
    int yawSpeed_238_, distancePerUpdate_23c_;
    Vector3i lineupEye_240_, lineupTarget_24c_;
    int minEyeHeight_258_;
};
struct Struct_ov000_0216d600 {
#if defined(jpn)
    unsigned char unknown_0_[0x79e0];
#else
    unsigned char unknown1_0_[0x77f0];
#endif
    int cameraPresetId_77f0_;
    Vector3i cameraPresetEye_77f4_, cameraPresetTarget_7800_;
};
extern "C" void ResetBattleCamera_ov000_0216d370(Struct_0202df68*, int, int, int);
extern "C" void SetCameraFieldOfView_0202e9a4(Struct_0202df68*, int);
extern "C" void func_ov000_0216d368(Struct_ov000_0216d368*, int, int, int);
extern "C" Struct_ov000_0216d600* GetBattleScene_ov000_02160130();
extern "C" void SetCameraOrbitFromEye_0202eab8(Struct_0202df68*);
extern "C" int ComputeBattleCameraMinEyeHeight_ov000_0216f210(Struct_0202df68*, int*);

static inline int inline_ov000_0216d600(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

// USA: AimBattleCameraAtLineup_ov000_0216d600
extern "C" ARM void AimBattleCameraAtLineup_ov000_0216d600(Struct_0202df68* camera, int isEnemyLineup, int isWideAngle, int eyeOffsetMode, float eyeOffsetX, float eyeOffsetY, float eyeOffsetZ, unsigned char isPresetUsed) {
    ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
    camera->shotMode_220_ = 2;
    int lineupWidth, lineupHeight;
    if (isEnemyLineup == 0) { lineupWidth = camera->partyLineupWidth_228_; lineupHeight = camera->partyLineupHeight_22c_; }
    else { lineupWidth = camera->enemyLineupWidth_230_; lineupHeight = camera->enemyLineupHeight_234_; }
    int fieldOfViewSine, fieldOfViewCosine;
    if (isWideAngle == 0) { fieldOfViewSine = 0x424; fieldOfViewCosine = fieldOfViewSine + 0xb50; }
    else {
        SetCameraFieldOfView_0202e9a4(camera, 0x16000);
        fieldOfViewSine = 0x5fe;
        fieldOfViewCosine = 0xed6;
    }
    lineupWidth = inline_ov000_0216d600(lineupWidth, fieldOfViewCosine);
    int eyeDistance = fix32_Divide(lineupWidth, (int)(2.2f * (float)fieldOfViewSine)) - 0x2800;
    int scaledLineupHeight = inline_ov000_0216d600(lineupHeight, fieldOfViewCosine);
    int heightFitDistance = fix32_Divide(scaledLineupHeight, (int)(1.5f * (float)fieldOfViewSine)) - 0x2800;
    if (heightFitDistance >= eyeDistance) eyeDistance = heightFitDistance;
    int minDistance = 0x6800;
    if (isWideAngle != 0) minDistance = 0x3000;
    if (eyeDistance < minDistance) eyeDistance = minDistance;
    lineupHeight /= 2;
    if (lineupHeight < 0x1333) lineupHeight = 0x1333;
    Struct_ov000_0216d368 eye, target;
    int eyeGroundDistance;
    func_ov000_0216d368(&eye, 0, lineupHeight, eyeDistance);
    func_ov000_0216d368(&target, 0, lineupHeight, 0);
    if (eye.y > 0x2000) eye.y = 0x2000;
    if (isWideAngle == 0) {
        if (eyeOffsetMode == 1) eye.y += 0x1000;
        else if (eyeOffsetMode == 2) {
            eye.x += (int)(4096.0f * eyeOffsetX);
            eye.y += (int)(4096.0f * eyeOffsetY);
            eye.z += (int)(4096.0f * eyeOffsetZ);
        } else if (eyeOffsetMode == 3) {
            camera->yawSpeed_238_ = 28;
            camera->distancePerUpdate_23c_ = 20;
            eye.x += (int)(4096.0f * eyeOffsetX);
            eye.y += (int)(4096.0f * eyeOffsetY);
            eye.z += (int)(4096.0f * eyeOffsetZ);
        }
    }
    if (isPresetUsed) {
        Struct_ov000_0216d600* battleScene = GetBattleScene_ov000_02160130();
        if (battleScene && battleScene->cameraPresetId_77f0_ != -1) {
            func_ov000_0216d368(&eye, battleScene->cameraPresetEye_77f4_.x, battleScene->cameraPresetEye_77f4_.y, battleScene->cameraPresetEye_77f4_.z);
            func_ov000_0216d368(&target, battleScene->cameraPresetTarget_7800_.x, battleScene->cameraPresetTarget_7800_.y, battleScene->cameraPresetTarget_7800_.z);
        }
    }
    if (isEnemyLineup == 0) { eye.z = -eye.z; target.z = -target.z; }
    camera->eye_4_ = eye;
    camera->target_10_ = target;
    SetCameraOrbitFromEye_0202eab8(camera);
    camera->lineupEye_240_ = eye;
    camera->lineupTarget_24c_ = target;
    camera->minEyeHeight_258_ = ComputeBattleCameraMinEyeHeight_ov000_0216f210(camera, &eyeGroundDistance);
}
