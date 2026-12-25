#include <globaldefs.h>

// USA: SetPartyMemberMinimapZoneGroupNumber_02053f6c
extern "C" ARM void SetPartyMemberMinimapZoneGroupNumber_02053f6c(void* member, unsigned char groupNumber) {
    *(unsigned char*)((char*)member + 0x1b0) = groupNumber;
}
