#include <globaldefs.h>

extern unsigned int gRandomState_020eef30;

// KEEP-NAME: the ROM symbol is the C library name, not a func_ tag.
// USA: func_02003d14
extern "C" ARM int rand() {
    gRandomState_020eef30 = gRandomState_020eef30 * 0x41c64e6d + 0x3039;
    return (int)(0x7fff & (gRandomState_020eef30 >> 16));
}
