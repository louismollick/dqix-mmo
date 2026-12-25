#include <globaldefs.h>

// USA: SetHostDayTimer_020103c8
extern "C" ARM void SetHostDayTimer_020103c8(void* gameState, float hostDayTimer) {
    if (!(hostDayTimer < 0.0f)) {
        *(float*)((char*)gameState + 0x3e0) = hostDayTimer;
    }
}
