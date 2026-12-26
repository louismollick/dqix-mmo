#include <globaldefs.h>

extern "C" void ResetMatrixStacks_020c5414(void);

// USA: ResetGeometryEngine_020c52e8
extern "C" ARM void ResetGeometryEngine_020c52e8(void) {
    *(volatile unsigned short*)0x4000060 |= 0x2000;
    *(volatile unsigned short*)0x4000060 |= 0x1000;
    ResetMatrixStacks_020c5414();
    *(volatile unsigned int*)0x40004a4 = 0x1f0080;
    *(volatile unsigned int*)0x40004a8 = 0;
    *(volatile unsigned int*)0x40004ac = 0;
}
