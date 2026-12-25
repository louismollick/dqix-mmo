#include <globaldefs.h>

// USA: IsMainScreenOnBottom_020938cc
extern "C" ARM int IsMainScreenOnBottom_020938cc() {
    return ((*(unsigned short*)0x4000304 & 0x8000) >> 15) != 1;
}
