#include <globaldefs.h>

typedef void (*Type_020c94e4)(void* arg);

struct Struct_020c94e4_2
{
    Type_020c94e4 completionProc_0_;
    void* pUserdata_4_;
    unsigned long unknown_8_;
    unsigned long alarmFrame_c_;
    short alarmLine_10_;
    short unknown_12_;
    Struct_020c94e4_2* unknown_14_;
    Struct_020c94e4_2* unknown_18_;
    int isRepeating_1c_;
    int unknown_20_;
    int isCancelled_24_;
};

struct Struct_02111654_5
{
    unsigned short unknown_0_;
    long unknown_4_;
    long frameCount_8_;
    Struct_020c94e4_2* pFirstAlarm_c_;
    Struct_020c94e4_2* unknown_10_;
};

extern Struct_02111654_5 gVCounterAlarmList_02111654;
extern "C" char gDTCMData_027e0000[];

struct Struct_020c94e4;
struct Struct_020c9384;
struct Struct_020c92d0;

unsigned int DisableSpecificInterrupts(unsigned int flagMask);
unsigned int AcknowledgeSpecificInterrupts(unsigned int flagMask);
extern "C" long UpdateVCounterFrameCount_020c96a8(int line);
extern "C" int GetVCounterAlarmTiming_020c965c(Struct_020c94e4* alarm, int frameCount, int line);
extern "C" void RemoveVCounterAlarm_020c9384(Struct_020c9384* alarm);
extern "C" void InsertVCounterAlarm_020c92d0(Struct_020c92d0* alarm);
extern "C" void ArmVCounterMatchInterrupt_020c945c(Struct_020c94e4_2* alarm);

#define DISPSTAT (*(volatile unsigned short*)0x04000004)
#define VCOUNT (*(volatile unsigned short*)0x04000006)

static inline long inline_020c94e4()
{
    return VCOUNT;
}

// USA: HandleVCounterMatchInterrupt_020c94e4
extern "C" ARM void HandleVCounterMatchInterrupt_020c94e4()
{
    Struct_020c94e4_2* alarm;
    Type_020c94e4 completionProc;
    long timing;
    long line;
    long frameCount;

    DisableSpecificInterrupts(4);
    DISPSTAT &= ~0x20;
    *(unsigned int*)((unsigned int)gDTCMData_027e0000 + 0x3ff8) |= 4;
    unsigned short dispstatValue = DISPSTAT;
    line = ((dispstatValue >> 8) & 0xff) | ((dispstatValue << 1) & 0x100);
    frameCount = UpdateVCounterFrameCount_020c96a8(line - 1);

    if (NULL == (alarm = gVCounterAlarmList_02111654.pFirstAlarm_c_))
    {
        return;
    }
    do
    {
        line = inline_020c94e4();
        frameCount = UpdateVCounterFrameCount_020c96a8(line);
        timing = GetVCounterAlarmTiming_020c965c((Struct_020c94e4*)alarm, frameCount, line);
        switch (timing)
        {
        case 0:
            ArmVCounterMatchInterrupt_020c945c(alarm);
            if (alarm->alarmLine_10_ != inline_020c94e4() || alarm->alarmFrame_c_ != frameCount)
            {
                return;
            }
            DisableSpecificInterrupts(4);
            DISPSTAT &= ~0x20;
            AcknowledgeSpecificInterrupts(4);
        case 1:
            completionProc = alarm->completionProc_0_;
            RemoveVCounterAlarm_020c9384((Struct_020c9384*)alarm);
            alarm->completionProc_0_ = NULL;
            if (completionProc)
            {
                completionProc(alarm->pUserdata_4_);
            }
            if (alarm->isRepeating_1c_ && !alarm->isCancelled_24_)
            {
                alarm->completionProc_0_ = completionProc;
                alarm->alarmFrame_c_ = gVCounterAlarmList_02111654.frameCount_8_ + 1;
                InsertVCounterAlarm_020c92d0((Struct_020c92d0*)alarm);
            }
            break;
        case 2:
            RemoveVCounterAlarm_020c9384((Struct_020c9384*)alarm);
            alarm->alarmFrame_c_ = gVCounterAlarmList_02111654.frameCount_8_ + 1;
            InsertVCounterAlarm_020c92d0((Struct_020c92d0*)alarm);
            break;
        }
    } while (NULL != (alarm = gVCounterAlarmList_02111654.pFirstAlarm_c_));
}
