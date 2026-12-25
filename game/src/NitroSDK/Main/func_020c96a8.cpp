#include <globaldefs.h>

unsigned int DisableIRQInterrupts(void);
unsigned int SetIRQInterruptState(int mask);

struct Struct_02111654_6 { int unknown_0_; int lastLine_4_; int frameCount_8_; };
extern Struct_02111654_6 gVCounterAlarmList_02111654;

// USA: UpdateVCounterFrameCount_020c96a8
extern "C" ARM int UpdateVCounterFrameCount_020c96a8(int line) {
    unsigned int oldState;
    oldState = DisableIRQInterrupts();
    if (line < gVCounterAlarmList_02111654.lastLine_4_) {
        gVCounterAlarmList_02111654.frameCount_8_++;
    }
    gVCounterAlarmList_02111654.lastLine_4_ = line;
    SetIRQInterruptState(oldState);
    return gVCounterAlarmList_02111654.frameCount_8_;
}
