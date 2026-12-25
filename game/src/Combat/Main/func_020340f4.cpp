#include <globaldefs.h>

// USA: ClearRemoteLeaderFlag_020340f4
extern "C" ARM void ClearRemoteLeaderFlag_020340f4(unsigned char* object) {
    object[0xc1] &= ~4;
}
