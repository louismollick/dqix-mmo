#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void GetMiniMedalProgress_ov004_0216794c(short* handedInCount, short* ownedCount, short* neededCount, unsigned char* hasEnoughMedals, int* nextRewardIndex);
extern "C" int func_ov004_02167a0c(void* arg0, int arg1);
extern "C" int func_ov004_02167a6c(void* arg0, void* arg1);

extern short data_ov004_02170012;

// USA: HandInMiniMedals_ov004_02167adc
extern "C" ARM int HandInMiniMedals_ov004_02167adc(void* menu) {
    short handedInCount, ownedCount, neededCount;
    unsigned char hasEnoughMedals;
    int nextRewardIndex;
    GetParty_02010828(GameState::GetInstance());
    GetMiniMedalProgress_ov004_0216794c(&handedInCount, &ownedCount, &neededCount, &hasEnoughMedals, &nextRewardIndex);
    if (nextRewardIndex < 0) {
        goto end;
    }
    if (handedInCount + ownedCount >= neededCount) {
        func_ov004_02167a0c(menu, (short)(neededCount - handedInCount));
        short rewardItemId = *(short*)((char*)&data_ov004_02170012 + nextRewardIndex * 4);
        func_ov004_02167a6c(menu, (void*)(int)rewardItemId);
    } else {
        func_ov004_02167a0c(menu, ownedCount);
    }
end:
    return 0;
}
