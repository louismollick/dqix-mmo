#include <globaldefs.h>
extern "C" void SetCameraFieldOfView_0202e9a4(struct Struct_0202df68*, int);

extern "C" void SetCameraOrbitFromArray_0202e694(void*, int*);

struct Struct_020a2800 {
    char unknown_0_[0x220];
    int orbitAngle_220_;
    int orbitHeight_224_;
    int orbitDistance_228_;
};

// USA: SetDefaultFollowCameraView_020a2800
extern "C" ARM void SetDefaultFollowCameraView_020a2800(struct Struct_020a2800* camera) {
    camera->orbitHeight_224_ = 0x6000;
    camera->orbitDistance_228_ = 0xb000;
    SetCameraOrbitFromArray_0202e694(camera, &camera->orbitAngle_220_);
    SetCameraFieldOfView_0202e9a4((struct Struct_0202df68*)(camera), (int)(0xf000));
}
