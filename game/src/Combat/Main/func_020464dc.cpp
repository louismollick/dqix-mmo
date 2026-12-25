#include <globaldefs.h>

// USA: SetMessageActorIndex_020464dc
extern "C" ARM void SetMessageActorIndex_020464dc(void* messageWindow, signed char actorIndex) {
    *((unsigned char*)messageWindow + 0x1880) = actorIndex;
}
