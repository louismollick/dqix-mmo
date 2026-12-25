#include <globaldefs.h>

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


unsigned int DisableIRQInterrupts(void);
unsigned int SetIRQInterruptState(int mask);
extern "C" int UpdateVCounterFrameCount_020c96a8(int line);
extern "C" void func_020c9be0(void);
struct Struct_020c92d0;
extern "C" void InsertVCounterAlarm_020c92d0(struct Struct_020c92d0* alarm);

// USA: SetRepeatingVCounterAlarm_020c93d0
extern "C" ARM void SetRepeatingVCounterAlarm_020c93d0(void* alarm, int alarmLine, int maxLateLines, int completionProc, int userdata) {
    unsigned int oldState = DisableIRQInterrupts();
    if (alarm == 0 || *(int*)alarm != 0) {
        func_020c9be0();
    }
    int line = *(volatile unsigned short*)0x4000006;
    int alarmFrame = UpdateVCounterFrameCount_020c96a8(line);
    *(int*)((char*)alarm + 0x1c) = 1;
    *(short*)((char*)alarm + 0x10) = (short)alarmLine;
    if (alarmLine <= line) alarmFrame = alarmFrame + 1;
    *(int*)((char*)alarm + 0xc) = alarmFrame;
    *(short*)((char*)alarm + 0x12) = (short)maxLateLines;
    *(int*)((char*)alarm + 0x0) = completionProc;
    *(int*)((char*)alarm + 0x4) = userdata;
    *(int*)((char*)alarm + 0x24) = 0;
    InsertVCounterAlarm_020c92d0((struct Struct_020c92d0*)alarm);
    SetIRQInterruptState(oldState);
}
