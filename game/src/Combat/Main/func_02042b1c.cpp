#include <globaldefs.h>

// USA: ResetMessageWindowFrameRect_02042b1c
extern "C" ARM void ResetMessageWindowFrameRect_02042b1c(unsigned char* messageWindow) {
    *(unsigned char**)(messageWindow + 0x1e20) = messageWindow + 0x914;
}
