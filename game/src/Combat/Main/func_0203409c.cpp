#include <globaldefs.h>

// USA: ClearPitfallTime_0203409c
extern "C" ARM void ClearPitfallTime_0203409c(unsigned char* gameObject) {
    *(unsigned short*)(gameObject + 0xc4) &= 0xFFFF8000;
}
