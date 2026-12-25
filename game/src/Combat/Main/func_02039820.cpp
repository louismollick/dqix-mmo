#include <globaldefs.h>

// USA: IsControllable_02039820
extern "C" ARM unsigned char IsControllable_02039820(void* object) {
    return *((unsigned char*)object + 0x252);
}
