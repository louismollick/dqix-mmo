#include <globaldefs.h>
#include "GameState/GameState.h"

struct Party_02053f7c;
extern "C" short CountOwnedItem_02086aec(struct Party_02053f7c* party, int itemId);

struct Struct_ov004_02170010 {
    short medalsNeeded_0_;
    short unknown_2_;
};
extern struct Struct_ov004_02170010 gMiniMedalRewards_ov004_02170010[];

// USA: GetMiniMedalProgress_ov004_0216794c
extern "C" ARM void GetMiniMedalProgress_ov004_0216794c(short* handedInCount, short* ownedCount, short* neededCount, char* hasEnoughMedals, int* nextRewardIndex) {
    *handedInCount = *(int*)((char*)GetParty_02010828(GameState::GetInstance()) + 0xf74);
    *ownedCount = CountOwnedItem_02086aec((struct Party_02053f7c*)GetParty_02010828(GameState::GetInstance()), 0x5617);
    *hasEnoughMedals = 0;
    short medalsHandedIn = *handedInCount;
    int i;
    for (i = 0; i < 10; i++) {
        if (gMiniMedalRewards_ov004_02170010[i].medalsNeeded_0_ > medalsHandedIn) {
            goto found;
        }
    }
    i = -1;
found:
    *nextRewardIndex = i;
    if (*nextRewardIndex >= 0) {
        *neededCount = gMiniMedalRewards_ov004_02170010[*nextRewardIndex].medalsNeeded_0_;
        if (*handedInCount + *ownedCount >= *neededCount) {
            *hasEnoughMedals = 1;
        }
    } else {
        *neededCount = 0;
        *hasEnoughMedals = 0;
    }
}
