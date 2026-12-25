#include <globaldefs.h>
#include "std_library_functions.h"
#include "Graphics/Vector.h"

extern char data_ov001_02164d10[];

struct Struct_ov001_02158828 {
    int unknown_0_;
    unsigned char unknown_4_[0xc];
    unsigned char unknown_10_[0xc];
    int unknown_1c_;
    int unknown_20_;
    int unknown_24_;
    char unknown_28_[0x20];
    void* unknown_48_;
};

extern "C" ARM void func_ov001_02158828(struct Struct_ov001_02158828* arg0);

struct Struct_ov001_021588e4 {
    Struct_ov001_02158828* pCommands_0_;
    int commandCount_4_;
    int pFirstViewCommand_8_;
    int pLastViewCommand_c_;
    int pFirstOrbitCommand_10_;
    int pLastOrbitCommand_14_;
    int pFirstShakeCommand_18_;
    int pLastShakeCommand_1c_;
    int unknown_20_;
    int unknown_24_;
    int unknown_28_;
    int unknown_2c_;
    int pViewLoopCommand_30_;
    int pOrbitLoopCommand_34_;
    int viewElapsedTicks_38_;
    int orbitElapsedTicks_3c_;
    int unknown_40_;
    int shakeFrameCount_44_;
    int unknown_48_;
    Vector3fix eye_4c_;
    Vector3fix target_58_;
    int yaw_64_;
    int height_68_;
    int distance_6c_;
    int isCommandOrbitRecorded_70_;
    int unknown_74_;
    int unknown_78_;
    Vector3fix unknown_7c_;
    int commandYaw_88_;
    int commandHeight_8c_;
    int commandDistance_90_;
    char unknown_94_[0x20];
    Vector3fix eyeVelocity_b4_;
    Vector3fix targetVelocity_c0_;
    int yawVelocity_cc_;
    int unknown_d0_;
    int heightVelocity_d4_;
    int distanceVelocity_d8_;
    Vector3fix unknown_dc_;
    Vector3fix unknown_e8_;
    Vector3fix unknown_f4_;
    Vector3fix unknown_100_;
    int unknown_10c_;
    Vector3fix lastEyeVelocity_110_;
    Vector3fix lastTargetVelocity_11c_;
    Vector3fix lastOrbitVelocity_128_;
    int isShaking_134_;
    Vector3fix shakeOffset_138_;
    Vector3fix unshakenEye_144_;
    Vector3fix unshakenTarget_150_;
    char unknown_15c_[0x8c4];
    void* pTrackedActorState_a20_;
    int isEyePlacedByOrbit_a24_;
};

// USA: ResetCameraCommandPlayer_ov001_021588e4
extern "C" ARM void ResetCameraCommandPlayer_ov001_021588e4(Struct_ov001_021588e4* cameraCommandPlayer) {
    cameraCommandPlayer->pOrbitLoopCommand_34_ = cameraCommandPlayer->pViewLoopCommand_30_ = 0;
    cameraCommandPlayer->viewElapsedTicks_38_ = 0;
    cameraCommandPlayer->orbitElapsedTicks_3c_ = 0;
    cameraCommandPlayer->unknown_40_ = 0;
    cameraCommandPlayer->shakeFrameCount_44_ = 0;
    cameraCommandPlayer->unknown_48_ = 0;
    memset(&cameraCommandPlayer->eye_4c_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->target_58_, 0, sizeof(Vector3fix));
    cameraCommandPlayer->distance_6c_ = 0;
    cameraCommandPlayer->height_68_ = 0;
    cameraCommandPlayer->yaw_64_ = 0;
    cameraCommandPlayer->isCommandOrbitRecorded_70_ = 0;
    cameraCommandPlayer->unknown_74_ = -1;
    cameraCommandPlayer->unknown_78_ = 0;
    memset(&cameraCommandPlayer->unknown_7c_, 0, sizeof(Vector3fix));
    strcpy(cameraCommandPlayer->unknown_94_, data_ov001_02164d10);
    cameraCommandPlayer->commandDistance_90_ = 0;
    cameraCommandPlayer->commandHeight_8c_ = 0;
    cameraCommandPlayer->commandYaw_88_ = 0;
    memset(&cameraCommandPlayer->eyeVelocity_b4_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->targetVelocity_c0_, 0, sizeof(Vector3fix));
    cameraCommandPlayer->distanceVelocity_d8_ = 0;
    cameraCommandPlayer->heightVelocity_d4_ = 0;
    cameraCommandPlayer->yawVelocity_cc_ = 0;
    memset(&cameraCommandPlayer->unknown_dc_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->unknown_e8_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->unknown_f4_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->unknown_100_, 0, sizeof(Vector3fix));
    cameraCommandPlayer->unknown_10c_ = 0;
    memset(&cameraCommandPlayer->lastEyeVelocity_110_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->lastTargetVelocity_11c_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->lastOrbitVelocity_128_, 0, sizeof(Vector3fix));
    cameraCommandPlayer->isShaking_134_ = 0;
    cameraCommandPlayer->isEyePlacedByOrbit_a24_ = 0;
    memset(&cameraCommandPlayer->shakeOffset_138_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->unshakenEye_144_, 0, sizeof(Vector3fix));
    memset(&cameraCommandPlayer->unshakenTarget_150_, 0, sizeof(Vector3fix));
    cameraCommandPlayer->pFirstViewCommand_8_ = 0;
    cameraCommandPlayer->pLastViewCommand_c_ = 0;
    cameraCommandPlayer->pFirstOrbitCommand_10_ = 0;
    cameraCommandPlayer->pLastOrbitCommand_14_ = 0;
    cameraCommandPlayer->pFirstShakeCommand_18_ = 0;
    cameraCommandPlayer->pLastShakeCommand_1c_ = 0;
    cameraCommandPlayer->unknown_20_ = 0;
    cameraCommandPlayer->unknown_24_ = 0;
    cameraCommandPlayer->unknown_28_ = 0;
    cameraCommandPlayer->unknown_2c_ = 0;
    cameraCommandPlayer->pTrackedActorState_a20_ = NULL;
    if (cameraCommandPlayer->pCommands_0_ == NULL || cameraCommandPlayer->commandCount_4_ <= 0) {
        return;
    }
    for (int i = 0; i < cameraCommandPlayer->commandCount_4_; i++) {
        func_ov001_02158828(&cameraCommandPlayer->pCommands_0_[i]);
    }
}
