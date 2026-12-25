#include <globaldefs.h>

// USA: SetMainWindow0Rect_020e2a54
extern "C" ARM void SetMainWindow0Rect_020e2a54(int left, int top, int right, int bottom) {
    *(volatile unsigned short*)0x4000040 = ((left << 8) & 0xff00) | (right & 0xff);
    *(volatile unsigned short*)0x4000044 = ((top << 8) & 0xff00) | (bottom & 0xff);
}
