#include <globaldefs.h>

// USA: ClearFadeInOnMove_02039d58
extern "C" ARM void ClearFadeInOnMove_02039d58(unsigned char* object) {
    object[0x1ce] &= ~4;
}
