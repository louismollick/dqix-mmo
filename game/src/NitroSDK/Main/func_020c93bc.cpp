#include <globaldefs.h>

struct Struct_020c93bc {
    int completionProc_0_;
    int unknown_4_;
    int unknown_8_;
    char unknown_c_[0x14];
    int unknown_20_;
};

// USA: ZeroInitializeVCounterAlarm_020c93bc
extern "C" ARM void ZeroInitializeVCounterAlarm_020c93bc(struct Struct_020c93bc* alarm) {
    alarm->completionProc_0_ = 0;
    alarm->unknown_8_ = 0;
    alarm->unknown_20_ = 0;
}
