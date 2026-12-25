#include <globaldefs.h>

unsigned int DisableIRQInterrupts(void);
unsigned int SetIRQInterruptState(int mask);
extern "C" int func_020cf88c(void);

struct Struct_02111818 {
    unsigned char unknown_0_[0xc];
    unsigned int unknown_c_;
    unsigned int pCallback_10_;
    unsigned int pDestination_14_;
    unsigned char unknown_18_[4];
    unsigned int callbackArgument_1c_;
    unsigned int requestType_20_;
    unsigned int unknown_24_;
};

extern struct Struct_02111818 gClockState_02111818;

// USA: RequestCurrentDate_020cf08c
extern "C" ARM int RequestCurrentDate_020cf08c(int date, int callback, int callbackArgument) {
    unsigned int priorState = DisableIRQInterrupts();
    if (gClockState_02111818.unknown_c_ != 0) {
        SetIRQInterruptState(priorState);
        return 1;
    }
    gClockState_02111818.unknown_c_ = 1;
    SetIRQInterruptState(priorState);
    gClockState_02111818.requestType_20_ = 0;
    gClockState_02111818.unknown_24_ = 0;
    gClockState_02111818.pDestination_14_ = date;
    gClockState_02111818.pCallback_10_ = callback;
    gClockState_02111818.callbackArgument_1c_ = callbackArgument;
    return func_020cf88c() ? 0 : 3;
}
