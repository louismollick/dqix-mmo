#include <globaldefs.h>

// USA: RemovePartyMemberFromBattle_020a367c
extern "C" ARM void RemovePartyMemberFromBattle_020a367c(unsigned char* battleSetup, int partyMemberIndex) {
    battleSetup[0x34] &= ~(1 << partyMemberIndex);
}
