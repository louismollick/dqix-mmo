#include <globaldefs.h>

// USA: SetMainWindow1Rect_020e2a20
extern "C" ARM void SetMainWindow1Rect_020e2a20(int left, int top, int right, int bottom) {
    *(volatile unsigned short*)0x4000042 = ((left << 8) & 0xff00) | (right & 0xff);
    *(volatile unsigned short*)0x4000046 = ((top << 8) & 0xff00) | (bottom & 0xff);
}
