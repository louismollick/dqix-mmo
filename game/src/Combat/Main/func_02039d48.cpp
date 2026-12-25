#include <globaldefs.h>

// USA: SetFadeInOnMove_02039d48
extern "C" ARM void SetFadeInOnMove_02039d48(unsigned char* object) {
    object[0x1ce] |= 4;
}
