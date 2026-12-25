#include <globaldefs.h>

#define POWCNT (*(volatile unsigned short*)0x04000304)

// USA: SetMainScreenOnTop_ov011_02187f4c
extern "C" ARM void SetMainScreenOnTop_ov011_02187f4c(unsigned int isOnTop) {
    POWCNT = (unsigned short)((POWCNT & ~0x8000) | (isOnTop << 15));
}
