#include <globaldefs.h>

struct Struct_02111654 {
    unsigned short isInitialized_0_;
    unsigned char unknown_2_[2];
    int lastLine_4_;
    int frameCount_8_;
    int pFirstAlarm_c_;
    int pLastAlarm_10_;
};

extern Struct_02111654 gVCounterAlarmList_02111654;
extern unsigned int DisableSpecificInterrupts(unsigned int mask);

// USA: InitializeVCounterAlarmList_020c9288
extern "C" ARM void InitializeVCounterAlarmList_020c9288() {
    if (gVCounterAlarmList_02111654.isInitialized_0_ != 0) {
        return;
    }
    gVCounterAlarmList_02111654.isInitialized_0_ = 1;
    gVCounterAlarmList_02111654.pFirstAlarm_c_ = 0;
    gVCounterAlarmList_02111654.pLastAlarm_10_ = 0;
    DisableSpecificInterrupts(4);
    gVCounterAlarmList_02111654.frameCount_8_ = 0;
    gVCounterAlarmList_02111654.lastLine_4_ = 0;
}
