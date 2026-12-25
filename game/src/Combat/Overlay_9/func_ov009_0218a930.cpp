#include <globaldefs.h>
#define COUNTER_OFFSET 0xd96


// USA: CountDownWaitTime_ov009_0218a930
extern "C" ARM int CountDownWaitTime_ov009_0218a930(char* menu, int tickCount) {
    short waitTime = *(short*)(menu + COUNTER_OFFSET);
    if (waitTime > tickCount) {
        *(short*)(menu + COUNTER_OFFSET) = waitTime - tickCount;
        goto ret1;
    }
    *(short*)(menu + COUNTER_OFFSET) = 0;
    return 0;
ret1:
    return 1;
}
