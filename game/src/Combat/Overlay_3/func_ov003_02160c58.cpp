#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov003_02160c58 {
    char unknown_0_[0xf70];
    unsigned int extraRosterSlots_f70_;
    char unknown_f74_[0x2c8c - 0xf74];
    unsigned char pattyMemberCount_2c8c_;
};

// USA: GetPattyMemberLimit_ov003_02160c58
extern "C" ARM void GetPattyMemberLimit_ov003_02160c58(int pattyMenu, short* outPattyMemberLimit, short* outFreeSlotCount) {
    short pattyMemberLimit = 12;
    unsigned char pattyMemberCount = ((Struct_ov003_02160c58*)GetParty_02010828(GameState::GetInstance()))->pattyMemberCount_2c8c_;
    pattyMemberLimit -= 4;
    Struct_ov003_02160c58* party = (Struct_ov003_02160c58*)GetParty_02010828(GameState::GetInstance());
    if (party->extraRosterSlots_f70_ > 4) {
        party->extraRosterSlots_f70_ = 4;
    }
    pattyMemberLimit += party->extraRosterSlots_f70_;
    if (pattyMemberLimit > 12) {
        pattyMemberLimit = 12;
    }
    *outPattyMemberLimit = pattyMemberLimit;
    *outFreeSlotCount = pattyMemberLimit - pattyMemberCount;
}
