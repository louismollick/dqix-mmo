#include <globaldefs.h>

extern "C" void InitializeVCounterAlarmList_020c9288();

struct Struct_020c93bc;
extern "C" void ZeroInitializeVCounterAlarm_020c93bc(struct Struct_020c93bc* alarm);

extern "C" void RunLoadingIndicatorAlarm_020dbc0c(void*);
extern "C" void SetRepeatingVCounterAlarm_020c93d0(void*, int, int, void*, void*);

// USA: StartLoadingIndicatorAlarm_020db228
extern "C" ARM void StartLoadingIndicatorAlarm_020db228(void* indicator) {
    InitializeVCounterAlarmList_020c9288();
    struct Struct_020c93bc* alarm = (struct Struct_020c93bc*)((char*)indicator + 0x14);
    ZeroInitializeVCounterAlarm_020c93bc(alarm);
    SetRepeatingVCounterAlarm_020c93d0(alarm, 0xe1, 0x1e, (void*)RunLoadingIndicatorAlarm_020dbc0c, indicator);
}
