#include <globaldefs.h>

struct Struct_020c92d0 {
    char unknown_0_[0xc];
    unsigned int alarmFrame_c_;
    short alarmLine_10_;
    short unknown_12_;
    struct Struct_020c92d0* pPrev_14_;
    struct Struct_020c92d0* pNext_18_;
};

struct Struct_02111654_2 {
    char unknown_0_[0xc];
    struct Struct_020c92d0* pFirstAlarm_c_;
    struct Struct_020c92d0* pLastAlarm_10_;
};

extern struct Struct_02111654_2 gVCounterAlarmList_02111654;

struct Struct_020c92d0_2;
extern "C" ARM void AppendVCounterAlarm_020c934c(struct Struct_020c92d0_2* alarm);
extern "C" void ArmVCounterMatchInterrupt_020c945c(void*);

// USA: InsertVCounterAlarm_020c92d0
extern "C" ARM void InsertVCounterAlarm_020c92d0(struct Struct_020c92d0* alarm) {
    struct Struct_020c92d0* queuedAlarm = gVCounterAlarmList_02111654.pFirstAlarm_c_;
    unsigned int alarmFrame;
    struct Struct_020c92d0* previousAlarm;
    if (queuedAlarm == NULL) goto append;
    alarmFrame = alarm->alarmFrame_c_;
loop:
    if (queuedAlarm->alarmFrame_c_ < alarmFrame) goto advance;
    if (queuedAlarm->alarmFrame_c_ != alarmFrame) goto insert;
    if (queuedAlarm->alarmLine_10_ <= alarm->alarmLine_10_) goto advance;
insert:
    previousAlarm = queuedAlarm->pPrev_14_;
    alarm->pPrev_14_ = previousAlarm;
    alarm->pNext_18_ = queuedAlarm;
    queuedAlarm->pPrev_14_ = alarm;
    if (previousAlarm != NULL) {
        previousAlarm->pNext_18_ = alarm;
        return;
    }
    gVCounterAlarmList_02111654.pFirstAlarm_c_ = alarm;
    ArmVCounterMatchInterrupt_020c945c(alarm);
    return;
advance:
    queuedAlarm = queuedAlarm->pNext_18_;
    if (queuedAlarm != NULL) goto loop;
append:
    AppendVCounterAlarm_020c934c((struct Struct_020c92d0_2*)alarm);
}
