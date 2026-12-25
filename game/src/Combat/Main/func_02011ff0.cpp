#include <globaldefs.h>
extern "C" struct Struct_02011ff0* FindPartyMemberDataByIndex_020108f0(void*, int);

struct Struct_02011ff0 {
    char unknown_0_[0x56b];
    unsigned char npcCompanionKind_56b_0_ : 4;
};

// USA: GetPartyMemberNPCCompanionKind_02011ff0
extern "C" ARM int GetPartyMemberNPCCompanionKind_02011ff0(void* gameState, int memberIndex) {
    struct Struct_02011ff0* memberData = FindPartyMemberDataByIndex_020108f0((void*)(gameState), (int)(memberIndex));
    return memberData ? memberData->npcCompanionKind_56b_0_ : 0;
}
