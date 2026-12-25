#include <globaldefs.h>

struct Struct_020c9384 {
    char unknown_0_[0x14];
    struct Struct_020c9384* pPrev_14_;
    struct Struct_020c9384* pNext_18_;
};

struct Struct_02111654_4 {
    char unknown_0_[0xc];
    struct Struct_020c9384* pFirstAlarm_c_;
    struct Struct_020c9384* pLastAlarm_10_;
};

extern struct Struct_02111654_4 gVCounterAlarmList_02111654;

// USA: RemoveVCounterAlarm_020c9384
extern "C" ARM void RemoveVCounterAlarm_020c9384(struct Struct_020c9384* alarm) {
    struct Struct_020c9384* previousAlarm;
    struct Struct_020c9384* nextAlarm;
    if (alarm == NULL) {
        return;
    }
    previousAlarm = alarm->pPrev_14_;
    nextAlarm = alarm->pNext_18_;
    if (nextAlarm != NULL) {
        nextAlarm->pPrev_14_ = previousAlarm;
    } else {
        gVCounterAlarmList_02111654.pLastAlarm_10_ = previousAlarm;
    }
    if (previousAlarm != NULL) {
        previousAlarm->pNext_18_ = nextAlarm;
    } else {
        gVCounterAlarmList_02111654.pFirstAlarm_c_ = nextAlarm;
    }
}
