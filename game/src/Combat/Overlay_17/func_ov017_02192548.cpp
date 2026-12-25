#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);

struct Struct_ov017_02192548 {
#if defined(jpn)
    unsigned char unknown_0_[0x2c6];
#else
    unsigned char unknown1_0_[0x2d2];
#endif
    unsigned char partyOrderIndex_2d2_;
};

// USA: GetNextPartyOrderIndex_ov017_02192548
extern "C" ARM int GetNextPartyOrderIndex_ov017_02192548(void) {
    GameState* gameState = GameState::GetInstance();
    int highestOrder = 0;
    for (int i = 1; i < 4; ++i) {
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, i);
        if (companion != NULL) {
            unsigned char partyOrderIndex = ((Struct_ov017_02192548*)companion)->partyOrderIndex_2d2_;
            if (highestOrder < partyOrderIndex) highestOrder = partyOrderIndex;
        }
    }
    return highestOrder + 1;
}
