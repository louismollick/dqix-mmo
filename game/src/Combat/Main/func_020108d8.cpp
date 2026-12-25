#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020108d8_2404 = 0x8cc };
#else
enum { Enum_020108d8_2404 = 0x964 };
#endif

// USA: GetPartyMemberDataByIndex_020108d8
extern "C" ARM void* GetPartyMemberDataByIndex_020108d8(char* gameState, int partyMemberIndex) {
    return gameState + 0x474 + partyMemberIndex * Enum_020108d8_2404;
}
