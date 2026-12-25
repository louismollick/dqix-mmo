#include <globaldefs.h>
#include <Graphics/Vector.h>

struct Struct_ov000_0216f210 {
    int unknown_0_;
    Vector3fix eye_4_;
};

// USA: ComputeBattleCameraMinEyeHeight_ov000_0216f210
extern "C" ARM fix32_t ComputeBattleCameraMinEyeHeight_ov000_0216f210(Struct_ov000_0216f210* camera, fix32_t* outEyeGroundDistance) {
    Vector3fix flatEye = camera->eye_4_;
    flatEye.y = 0;
    fix32_t eyeGroundDistance = Vector3fix_Length(&flatEye);
    *outEyeGroundDistance = eyeGroundDistance;
    if (eyeGroundDistance < 0x8000) {
        return 0;
    }
    if (eyeGroundDistance > 0x11000) {
        eyeGroundDistance = 0x11000;
    }
    fix32_t ratio = fix32_Divide(eyeGroundDistance - 0x8000, 0x9000);
    fix32_t easedRatio = 0x1000 - fix32cos(FIX32_MULTIPLY(ratio, 0x1922));
    if (easedRatio < 0) {
        easedRatio = 0;
    }
    return FIX32_MULTIPLY(easedRatio, 0x5000);
}
