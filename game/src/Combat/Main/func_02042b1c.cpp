#include <globaldefs.h>

// USA: ResetMessageWindowFrameRect_02042b1c
extern "C" ARM void ResetMessageWindowFrameRect_02042b1c(unsigned char* messageWindow) {
#if defined(jpn)
    *(unsigned char**)(messageWindow + 0x1c44) = messageWindow + 0x7e4;
#else
    *(unsigned char**)(messageWindow + 0x1e20) = messageWindow + 0x914;
#endif
}
