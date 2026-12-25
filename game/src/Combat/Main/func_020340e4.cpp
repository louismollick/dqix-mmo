#include <globaldefs.h>

// USA: SetRemoteLeaderFlag_020340e4
extern "C" ARM void SetRemoteLeaderFlag_020340e4(unsigned char* object) {
    object[0xc1] |= 4;
}
