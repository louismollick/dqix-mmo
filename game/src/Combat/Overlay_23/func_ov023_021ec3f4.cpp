#include <globaldefs.h>
#include "NitroSDK/Graphics.h"

// USA: SetBG3Control_ov023_021ec3f4
extern "C" ARM void SetBG3Control_ov023_021ec3f4(int screenSize, int colorMode, int screenBase, int arg3) {
    BG3CNT = (unsigned short)((BG3CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (arg3 << 2));
}
