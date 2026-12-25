#include <globaldefs.h>

// USA: AddPartyMemberToBattle_020a35cc
extern "C" ARM void AddPartyMemberToBattle_020a35cc(unsigned char* battleSetup, unsigned char partyMemberIndex) {
    battleSetup[0x34] |= 1 << partyMemberIndex;
}
