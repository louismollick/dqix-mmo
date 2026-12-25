#include <globaldefs.h>

// USA: ReadSubDisplayWindows_020e2bac
extern "C" ARM int ReadSubDisplayWindows_020e2bac() {
    return (*(volatile unsigned int *)0x4001000 & 0xe000) >> 13;
}
