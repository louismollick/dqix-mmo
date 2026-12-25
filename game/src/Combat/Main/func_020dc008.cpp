#include <globaldefs.h>

// USA: ReadSubActiveComponents_020dc008
extern "C" ARM int ReadSubActiveComponents_020dc008() {
    return (*(unsigned int*)0x4001000 & 0x1f00) >> 8;
}
