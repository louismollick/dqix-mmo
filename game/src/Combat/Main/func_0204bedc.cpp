#include <globaldefs.h>

// USA: CanDisembark_0204bedc
extern "C" ARM int CanDisembark_0204bedc(unsigned short* groundAttributes) {
    return ((groundAttributes[1] & 0x3e0) >> 5) != 0;
}
