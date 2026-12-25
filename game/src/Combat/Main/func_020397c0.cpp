#include <globaldefs.h>

// USA: EnablePlayerControl_020397c0
extern "C" ARM void EnablePlayerControl_020397c0(void* object) {
    *(unsigned char*)((char*)object + 0x253) = 1;
}
