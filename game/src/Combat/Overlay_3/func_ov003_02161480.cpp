#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);

struct Struct_ov003_02161480 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

// USA: ResetPartyFollowTrails_ov003_02161480
extern "C" ARM void ResetPartyFollowTrails_ov003_02161480(void) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov003_02161480* party = (struct Struct_ov003_02161480*)GetParty_02010828(gameState);
    unsigned char protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
    for (unsigned char i = 0; i < party->memberCount_f7c_; i++) {
        if (protagonistObjectIndex != party->memberObjectIndices_f78_[i]) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(party->memberObjectIndices_f78_[i]);
            if (partyMember != NULL) {
                ResetFollowTrail_02039d24((unsigned char*)partyMember);
            }
        }
    }
}
