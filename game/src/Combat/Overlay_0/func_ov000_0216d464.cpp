#include <globaldefs.h>

struct Struct_0204a170;
struct Camera_0202e6a8;
struct Camera_0202e71c;

extern "C" void UpdateKeyControlledCamera_020a2d14(void* camera);
extern "C" int GetKeyControlledCameraMode_020a3570(struct Struct_0204a170* camera);
extern "C" void FadeCombatantsNearCamera_ov000_0216f3d4(void* camera);
extern "C" void UpdateActorTargetCamera_ov000_0216ea38(void* camera);
extern "C" void UpdateCameraOrbitEasing_ov000_0216f0d0(void* camera);
extern "C" int GetCameraYaw_0202e7f0(void* camera);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void SetCameraYaw_0202e6a8(struct Camera_0202e6a8* camera, int yaw);
extern "C" int GetCameraDistance_0202e800(void* camera);
extern "C" void SetCameraDistance_0202e71c(struct Camera_0202e71c* camera, int distance);
extern "C" void func_ov000_0216f2b8(void* arg0);

struct Struct_ov000_0216d464 {
    unsigned char unknown_0_[0x238];
    int yawSpeed_238_;
    int distancePerUpdate_23c_;
};

// USA: UpdateBattleCamera_ov000_0216d464
extern "C" ARM void UpdateBattleCamera_ov000_0216d464(struct Struct_ov000_0216d464* camera) {
    UpdateKeyControlledCamera_020a2d14(camera);
    if (GetKeyControlledCameraMode_020a3570((struct Struct_0204a170*)camera) != 0) {
        FadeCombatantsNearCamera_ov000_0216f3d4(camera);
        return;
    }
    UpdateActorTargetCamera_ov000_0216ea38(camera);
    UpdateCameraOrbitEasing_ov000_0216f0d0(camera);
    if (camera->yawSpeed_238_ != 0) {
        int yaw = GetCameraYaw_0202e7f0(camera);
        int newYaw = fix32ReduceAngle0To2Pi(yaw + camera->yawSpeed_238_);
        SetCameraYaw_0202e6a8((struct Camera_0202e6a8*)camera, newYaw);
    }
    if (camera->distancePerUpdate_23c_ != 0) {
        int distance = GetCameraDistance_0202e800(camera);
        int distanceChange = camera->distancePerUpdate_23c_;
        int newDistance = (distanceChange < distance) ? (distance + distanceChange) : 0;
        if (newDistance < 0x3000) {
            newDistance = 0x3000;
        }
        SetCameraDistance_0202e71c((struct Camera_0202e71c*)camera, newDistance);
    }
    func_ov000_0216f2b8(camera);
    FadeCombatantsNearCamera_ov000_0216f3d4(camera);
}
