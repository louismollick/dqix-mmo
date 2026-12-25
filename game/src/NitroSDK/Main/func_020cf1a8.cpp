#include <globaldefs.h>

extern char gClockState_02111818;
extern "C" int RequestCurrentTime_020cf134(int time, void (*callback)(int), int callbackArgument);
extern "C" void func_020cf864(void);
extern "C" void func_020cf854(int arg0);

// USA: GetCurrentTime_020cf1a8
extern "C" ARM int GetCurrentTime_020cf1a8(int time) {
    int result = RequestCurrentTime_020cf134(time, func_020cf854, 0);
    *(int*)(&gClockState_02111818 + 0x2c) = result;
    if (result == 0) {
        func_020cf864();
    }
    return *(int*)(&gClockState_02111818 + 0x2c);
}
