#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void GetExistingPartyOrder_020dc4d0(signed char*, signed char*);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" int GetLeaderObjectIndex_020546a8(void*);
static inline int inline_020dc548(int arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: GetLeaderGroupOfMember_020dc548
extern "C" ARM void GetLeaderGroupOfMember_020dc548(int memberIndex, signed char* outMembers, signed char* outCount) {
    if (!inline_020dc548(memberIndex)) { *outCount = 0; return; }
    GameState* gameState = GameState::GetInstance();
    signed char partyOrder[4], partyCount;
    GetExistingPartyOrder_020dc4d0(partyOrder, &partyCount);
    signed char groups[4][4];
    int leaderIndex = -1;
    signed char nextSlot = 0;
    signed char currentGroup = 0;
    signed char groupSizes[4] = {};
    for (signed char i = 0; i < partyCount; ++i) {
        int objectIndex = partyOrder[i];
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, objectIndex);
        if (companion) {
            if (leaderIndex == GetLeaderObjectIndex_020546a8(companion)) {
                groups[currentGroup][nextSlot] = objectIndex;
                ++groupSizes[currentGroup];
                ++nextSlot;
            }
        } else {
            gameState->GetPartyMemberByIndex(objectIndex);
            if (leaderIndex >= 0) ++currentGroup;
            groups[currentGroup][0] = objectIndex;
            ++groupSizes[currentGroup];
            nextSlot = 0;
            ++nextSlot;
            leaderIndex = objectIndex;
        }
    }
    for (signed char group = 0; group < 4; ++group) {
        bool hasMember = false;
        for (signed char slot = 0; slot < groupSizes[group]; ++slot) {
            if (memberIndex == groups[group][slot]) hasMember = true;
        }
        if (hasMember) {
            if (outMembers) memcpy(outMembers, groups[group], groupSizes[group]);
            *outCount = groupSizes[group];
            break;
        }
    }
}
