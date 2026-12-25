#include <globaldefs.h>

// USA: TestPartyMemberFlags_02039790
extern "C" ARM int TestPartyMemberFlags_02039790(void* partyMember, int flagMask) {
    return *(unsigned char*)((char*)partyMember + 0x1ce) & flagMask;
}
