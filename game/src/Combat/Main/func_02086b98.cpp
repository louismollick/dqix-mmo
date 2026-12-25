#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_0201bdac_4 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

// USA: IsPartyDead_02086b98
extern "C" ARM int IsPartyDead_02086b98(struct Struct_0201bdac_4* party) {
    GameState* gameState = GameState::GetInstance();
    int i;
    for (i = 0; i < party->memberCount_f7c_; i++) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, party->memberObjectIndices_f78_[i]);
        if (member != NULL) {
            int* statusFlags = *(int**)((char*)member + 0x130);
            if ((*statusFlags & 1) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
