#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct StringTable_0201099c_14;

struct CallToArms_02092aa4 {
    SafeAllocator unknown_0_;
    char unknown_14_[0x2c - 0x14];
    int loadTaskId_2c_;
    short messageIndex_30_;
    short messageDelay_32_;
    unsigned char step_34_;
    unsigned char subStep_35_;
    unsigned char fontReloadStep_36_;
    unsigned char flags_37_;
    unsigned char callerIndex_38_;
    unsigned char noticeDelayCount_39_;
    unsigned char isHostDisconnected_3a_;
    unsigned char hasNothingHappened_3b_;
};

// USA: ResetCallToArms_02092aa4
extern "C" ARM void ResetCallToArms_02092aa4(CallToArms_02092aa4* callToArms, int callerIndex) {
    callToArms->unknown_0_.ResetAllocatorPointer();
    ((StringList*)((struct StringTable_0201099c_14*)((char*)callToArms + 0x14)))->Reset();

    callToArms->loadTaskId_2c_ = -1;
    callToArms->messageIndex_30_ = -1;
    callToArms->messageDelay_32_ = 0;
    callToArms->step_34_ = 0;
    callToArms->subStep_35_ = 0;
    callToArms->fontReloadStep_36_ = 0;
    callToArms->flags_37_ = 0;
    callToArms->callerIndex_38_ = callerIndex;
    callToArms->noticeDelayCount_39_ = 0;
    callToArms->isHostDisconnected_3a_ = 0;
    callToArms->hasNothingHappened_3b_ = 0;

    unsigned char* partyBytes = (unsigned char*)GetParty_02010828(GameState::GetInstance());
    unsigned char i;
    for (i = 0; i < partyBytes[0xf7c]; i++) {
        unsigned char* indexedPartyBytes = partyBytes + i;
        if (indexedPartyBytes[0xf78] == 0) {
            callToArms->flags_37_ |= 1;
            return;
        }
    }
}
