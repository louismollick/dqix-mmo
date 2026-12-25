#include <globaldefs.h>
#include "NitroSDK/Graphics.h"

// USA: SetBG2Control_ov023_021ec454
extern "C" ARM void SetBG2Control_ov023_021ec454(int screenSize, int colorMode, int screenBase, int characterBase) {
    BG2CNT = (unsigned short)((BG2CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (characterBase << 2));
}
