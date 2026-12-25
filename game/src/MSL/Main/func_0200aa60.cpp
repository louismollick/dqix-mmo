#include <globaldefs.h>

/** The sign bit of a double. */
// USA: func_0200aa60
extern "C" ARM int func_0200aa60(double value) {
    return ((int*)&value)[1] & 0x80000000;
}
