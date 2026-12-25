#include <globaldefs.h>

struct Struct_020c94e4 {
    char unknown_0_[0xc];
    int alarmFrame_c_;
    short alarmLine_10_;
    short maxLateLines_12_;
};

// USA: GetVCounterAlarmTiming_020c965c
extern "C" ARM int GetVCounterAlarmTiming_020c965c(struct Struct_020c94e4* alarm, int frameCount, int line) {
    int frameDelta = frameCount - alarm->alarmFrame_c_;
    int lineDelta = line - alarm->alarmLine_10_;
    if (frameDelta < 0 || (frameDelta == 0 && lineDelta < 0)) return 0;
    if (lineDelta < 0) lineDelta += 0x107;
    if (lineDelta <= alarm->maxLateLines_12_) return 1;
    return 2;
}
