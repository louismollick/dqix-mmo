#include <globaldefs.h>
#include "Combat/ActorAction.h"
#if defined(jpn)
#define COMBAT_FIELD(x) ((x) - 12)
#else
#define COMBAT_FIELD(x) (x)
#endif

extern "C" void InitPartyMemberBase_02052a4c(void*);

// USA: InitPartyMember_02037d10
extern "C" ARM void InitPartyMember_02037d10(void* partyMember) {
    signed char* partyMemberBytes = (signed char*)partyMember;
    InitPartyMemberBase_02052a4c(partyMember);
    *(unsigned short*)(partyMemberBytes + 0x0) |= 0x800;
    partyMemberBytes[COMBAT_FIELD(0x1cb)] = -1;
    partyMemberBytes[COMBAT_FIELD(0x1cc)] = 0;
    partyMemberBytes[COMBAT_FIELD(0x1c8)] = -1;
    partyMemberBytes[COMBAT_FIELD(0x1c9)] = 0;
    partyMemberBytes[COMBAT_FIELD(0x1ca)] = -1;
    partyMemberBytes[COMBAT_FIELD(0x1cd)] = 0;
    partyMemberBytes[COMBAT_FIELD(0x1ce)] = 0;
    partyMemberBytes[COMBAT_FIELD(0x250)] = 1;
    partyMemberBytes[COMBAT_FIELD(0x251)] = 0;
    partyMemberBytes[COMBAT_FIELD(0x252)] = 1;
    partyMemberBytes[COMBAT_FIELD(0x253)] = 1;
    partyMemberBytes[COMBAT_FIELD(0x254)] = 0;
    *(int*)(partyMemberBytes + COMBAT_FIELD(0x264)) = 0;
    *(int*)(partyMemberBytes + COMBAT_FIELD(0x260)) = -1;
    partyMemberBytes[COMBAT_FIELD(0x255)] = -1;
    *(unsigned short*)(partyMemberBytes + COMBAT_FIELD(0x256)) = 0;
    struct LadderAction_02037d10* ladderAction = (struct LadderAction_02037d10*)(partyMemberBytes + COMBAT_FIELD(0x26c));
    *(int*)(partyMemberBytes + COMBAT_FIELD(0x268)) = 0;
    ResetLadderAction_02038508(ladderAction);
}
