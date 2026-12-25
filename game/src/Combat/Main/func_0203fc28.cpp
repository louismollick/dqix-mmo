#include <globaldefs.h>

// USA: WriteTexCoords_0203fc28
extern "C" ARM void WriteTexCoords_0203fc28(int x, int y) {
    *(volatile unsigned int*)0x4000488 =
        (unsigned short)(short)(x >> 8) | ((unsigned short)(short)(y >> 8) << 16);
}
