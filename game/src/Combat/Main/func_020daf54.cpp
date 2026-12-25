#include <globaldefs.h>

// USA: ReadSubScreenLayers_020daf54
extern "C" ARM int ReadSubScreenLayers_020daf54(void) {
    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
    return (*subDisplayControl & 0x1f00) >> 8;
}
