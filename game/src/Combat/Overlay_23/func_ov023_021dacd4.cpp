#include <globaldefs.h>

// USA: DrawFadeQuad_ov023_021dacd4
extern "C" ARM void DrawFadeQuad_ov023_021dacd4(void* menu, int color, int alpha) {
    *(volatile unsigned int*)0x40004a8 = 0x900000;
    *(volatile unsigned int*)0x40004a4 = (alpha << 0x10) | 0xc0;
    *(volatile unsigned int*)0x4000444 = 0;
    *(volatile unsigned int*)0x4000470 = 0;
    *(volatile unsigned int*)0x4000470 = 0;
    *(volatile unsigned int*)0x4000470 = -0x80000;
    *(volatile unsigned int*)0x400046c = 0x100000;
    *(volatile unsigned int*)0x400046c = 0xc0000;
    *(volatile unsigned int*)0x400046c = 0;
    *(volatile unsigned int*)0x4000500 = 1;
    *(volatile unsigned int*)0x4000480 = color;

    int vertexValue = 0x10001000;
    *(volatile unsigned int*)0x400048c = vertexValue;
    *(volatile unsigned int*)0x400048c = 0;
    *(volatile unsigned int*)0x400048c = vertexValue + 0xe000;
    *(volatile unsigned int*)0x400048c = 0;
    *(volatile unsigned int*)0x400048c = 0x10000 - vertexValue;
    *(volatile unsigned int*)0x400048c = 0;
    *(volatile unsigned int*)0x400048c = vertexValue - 0x20000000;
    *(volatile unsigned int*)0x400048c = 0;

    *(volatile unsigned int*)0x4000504 = 0;
    *(volatile unsigned int*)0x4000448 = 1;
}
