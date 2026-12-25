#include <globaldefs.h>

// USA: ApplyPlayerControlRequest_02039830
extern "C" ARM void ApplyPlayerControlRequest_02039830(void* object) {
#if defined(jpn)
    *(unsigned char*)((char*)object + 0x246) = *(unsigned char*)((char*)object + 0x247);
#else
    *(unsigned char*)((char*)object + 0x252) = *(unsigned char*)((char*)object + 0x253);
#endif
}
