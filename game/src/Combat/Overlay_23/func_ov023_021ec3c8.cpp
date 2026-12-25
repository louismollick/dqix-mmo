#include <globaldefs.h>
#include <NitroSDK/Graphics.h>

// USA: SetBG3SubControl_ov023_021ec3c8
extern "C" ARM void SetBG3SubControl_ov023_021ec3c8(int screenSize, int colorMode, int screenBase, int arg3) {
    BG3CNTSUB = (unsigned short)((BG3CNTSUB & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (arg3 << 2));
}
