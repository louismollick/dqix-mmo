#include <globaldefs.h>

// USA: SetPartyMemberMinimapZoneGroupNumber_02053f6c
extern "C" ARM void SetPartyMemberMinimapZoneGroupNumber_02053f6c(void* member, unsigned char groupNumber) {
#if defined(jpn)
    *(unsigned char*)((char*)member + 0x1a4) = groupNumber;
#else
    *(unsigned char*)((char*)member + 0x1b0) = groupNumber;
#endif
}
