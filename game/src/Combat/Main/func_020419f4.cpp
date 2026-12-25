#include <globaldefs.h>

// USA: WriteTexCoords_020419f4
extern "C" ARM void WriteTexCoords_020419f4(int x, int y) {
    *(volatile unsigned int*)0x4000488 =
        (unsigned short)(short)(x >> 8) | ((unsigned short)(short)(y >> 8) << 16);
}
