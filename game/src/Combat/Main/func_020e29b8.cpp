#include <globaldefs.h>

// USA: SetSubWindow1Rect_020e29b8
extern "C" ARM void SetSubWindow1Rect_020e29b8(int left, int top, int right, int bottom) {
    volatile unsigned short* windowRegisters = (volatile unsigned short*)0x4001042;
    windowRegisters[0] = ((left << 8) & 0xff00) | (right & 0xff);
    windowRegisters[2] = ((top << 8) & 0xff00) | (bottom & 0xff);
}
