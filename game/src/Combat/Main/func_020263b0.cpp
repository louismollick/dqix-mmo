#include <globaldefs.h>

// USA: func_020263b0
extern "C" ARM void func_020263b0(unsigned char* arg0, unsigned int arg1) {
    if (arg1 < 4) {
        arg0[0x75D] |= 1 << arg1;
    }
}
