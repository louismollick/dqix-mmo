#include <globaldefs.h>

struct Struct_02032fd0 {
    char unknown_0_[0xba];
    short shakeOffset_ba_;
    short shakeTime_bc_;
};

// USA: StartShake_02032fd0
extern "C" ARM void StartShake_02032fd0(Struct_02032fd0* gameObject, short shakeOffset, unsigned short shakeTime) {
    gameObject->shakeOffset_ba_ = shakeOffset;
    gameObject->shakeTime_bc_ = shakeTime;
}
