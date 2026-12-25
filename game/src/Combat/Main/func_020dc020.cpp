#include <globaldefs.h>

// USA: ReadMainActiveComponents_020dc020
extern "C" ARM int ReadMainActiveComponents_020dc020(void) {
    volatile unsigned int* var0 = (volatile unsigned int*)0x4000000;
    return (*var0 & 0x1f00) >> 8;
}
