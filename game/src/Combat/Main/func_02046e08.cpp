#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"

struct Struct_02046e08 {
    int elapsedTicks_0_;
    int unknown_4_;
    int cameraRollDegrees_8_;
    float cameraHalfAngle_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    unsigned char isFadeOutPending_1c_;
    unsigned char unknown_1d_;
    int unknown_20_;
    SafeAllocator ownAllocator_24_;
    int pAllocator_38_;
    Object3D effectObject_3c_;
    int pEffectObject_e8_;
    int loadTaskId_ec_;
};

// USA: func_02046e08
extern "C" ARM void func_02046e08(Struct_02046e08* arg0) {
    arg0->elapsedTicks_0_ = 0;
    arg0->unknown_4_ = 0;
    arg0->unknown_20_ = 0;
    arg0->cameraRollDegrees_8_ = 0;
    arg0->cameraHalfAngle_c_ = 15.0f;
    arg0->loadTaskId_ec_ = -1;
    arg0->isFadeOutPending_1c_ = 1;
    arg0->unknown_1d_ = 1;
    arg0->effectObject_3c_.Initialize();
    arg0->ownAllocator_24_.ResetAllocatorPointer();
    arg0->pAllocator_38_ = 0;
    arg0->pEffectObject_e8_ = 0;
    arg0->unknown_10_ = 0;
    arg0->unknown_14_ = 0;
    arg0->unknown_18_ = 0;
}
