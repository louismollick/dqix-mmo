#include <globaldefs.h>

extern "C" void _ZN8Vector3iaSERKS_(int* arg0, int* arg1);

struct Struct_0202ed7c {
    int motionType_0_;    // 0x0
    int currentValue_4_[3]; // 0x4
    int targetValue_10_[3];   // 0x10
    int speed_1c_;     // 0x1c
    int maxSpeed_20_;     // 0x20
    int acceleration_24_;     // 0x24
};

// USA: StartAcceleratedCameraMotion_020a0d6c
extern "C" ARM void StartAcceleratedCameraMotion_020a0d6c(struct Struct_0202ed7c* motion, int* startValue, int* targetValue, int initialSpeed, int maxSpeed, int acceleration) {
    _ZN8Vector3iaSERKS_(motion->currentValue_4_, startValue);
    _ZN8Vector3iaSERKS_(motion->targetValue_10_, targetValue);
    motion->speed_1c_ = initialSpeed;
    motion->maxSpeed_20_ = maxSpeed;
    motion->acceleration_24_ = acceleration;
    if (acceleration == 0) motion->acceleration_24_ = maxSpeed;
    motion->motionType_0_ = 1;
}
