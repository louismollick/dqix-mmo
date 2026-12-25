#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02053c4c_336 = 0x144 };
#else
enum { Enum_02053c4c_336 = 0x150 };
#endif

// USA: AttachPartyMemberData_02053c4c
extern "C" ARM void AttachPartyMemberData_02053c4c(char* member, char* memberData) {
    *(char**)(member + Enum_02053c4c_336) = memberData;
    *(char**)(member + 0x134) = memberData + 0x3c;
    *(char**)(member + 0x130) = memberData + 0x18;
    *(char**)(member + 0x138) = memberData + 0x94;
}
