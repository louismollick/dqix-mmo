#include <globaldefs.h>

// USA: CountDownWaitTime_ov017_021a85e8
#pragma optimize_for_size off
extern "C" ARM int CountDownWaitTime_ov017_021a85e8(unsigned char* task, int tickCount) {
    short* waitTime = (short*)(task + 0x38);
    if (*waitTime > tickCount) {
        *waitTime -= tickCount;
    } else {
        *waitTime = 0;
        return 0;
    }
    return 1;
}
