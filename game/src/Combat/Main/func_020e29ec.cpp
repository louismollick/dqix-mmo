#include <globaldefs.h>

// USA: SetSubWindow0Rect_020e29ec
extern "C" ARM void SetSubWindow0Rect_020e29ec(int left, int top, int right, int bottom) {
    *(volatile unsigned short*)0x4001040 = ((left << 8) & 0xff00) | (right & 0xff);
    *(volatile unsigned short*)0x4001044 = ((top << 8) & 0xff00) | (bottom & 0xff);
}
