#include <globaldefs.h>

struct Struct_020c92d0_2 {
    unsigned char unknown_0_[0x14];
    Struct_020c92d0_2* pPrev_14_; // +0x14
    Struct_020c92d0_2* pNext_18_; // +0x18
};

struct Struct_02111654_3 {
    unsigned char unknown_0_[0xc];
    Struct_020c92d0_2* pFirstAlarm_c_; // +0xc
    Struct_020c92d0_2* pLastAlarm_10_; // +0x10
};

extern Struct_02111654_3 gVCounterAlarmList_02111654;
extern "C" void ArmVCounterMatchInterrupt_020c945c(void*);

// USA: AppendVCounterAlarm_020c934c
extern "C" ARM void AppendVCounterAlarm_020c934c(Struct_020c92d0_2* alarm) {
    Struct_020c92d0_2* lastAlarm = gVCounterAlarmList_02111654.pLastAlarm_10_;
    alarm->pPrev_14_ = lastAlarm;
    alarm->pNext_18_ = NULL;
    gVCounterAlarmList_02111654.pLastAlarm_10_ = alarm;
    if (lastAlarm != NULL) {
        lastAlarm->pNext_18_ = alarm;
        return;
    }
    gVCounterAlarmList_02111654.pFirstAlarm_c_ = alarm;
    ArmVCounterMatchInterrupt_020c945c(alarm);
}
