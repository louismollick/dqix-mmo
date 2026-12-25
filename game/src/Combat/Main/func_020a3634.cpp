#include <globaldefs.h>

extern "C" ARM int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);

// USA: CollectBattleMemberIndices_020a3634
extern "C" ARM int CollectBattleMemberIndices_020a3634(unsigned char* battleSetup, short* battleMemberIndices) {
    int i;
    int count = 0;
    for (i = 0; i < 4; i++) {
        if (IsPartyMemberInBattle_020a35e0(battleSetup, i)) {
            battleMemberIndices[count] = i;
            count++;
        }
    }
    return count;
}
