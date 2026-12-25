#include <globaldefs.h>

enum { Enum_02053f74_432 = 0x1b0 };

// USA: GetPartyMemberMinimapZoneGroupNumber_02053f74
extern "C" ARM unsigned char GetPartyMemberMinimapZoneGroupNumber_02053f74(void* member) {
    return *(unsigned char*)((char*)member + Enum_02053f74_432);
}
