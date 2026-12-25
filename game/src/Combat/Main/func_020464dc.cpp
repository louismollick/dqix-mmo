#include <globaldefs.h>

// USA: SetMessageActorIndex_020464dc
extern "C" ARM void SetMessageActorIndex_020464dc(void* messageWindow, signed char actorIndex) {
#if defined(jpn)
    *((unsigned char*)messageWindow + 0x1750) = actorIndex;
#else
    *((unsigned char*)messageWindow + 0x1880) = actorIndex;
#endif
}
