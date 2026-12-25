#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
enum { Enum_ov003_0215e1ec_963 = 0x3db };
#else
enum { Enum_ov003_0215e1ec_963 = 0x3c3 };
#endif

extern "C" void __clear(void* arg0, int arg1);
extern "C" unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);

struct Struct_ov003_0215e1ec {
    unsigned int unknown_0_;
    unsigned short currHP_4_;
};

struct Struct_ov003_0215e1ec_2 {
    char unknown_0_[Enum_ov003_0215e1ec_963];
    unsigned char guestCount_3c3_;
    unsigned char guests_3c4_[4];
};

// USA: CollectInnGuests_ov003_0215e1ec
extern "C" ARM void CollectInnGuests_ov003_0215e1ec(struct Struct_ov003_0215e1ec_2* inn) {
    GameState* gameState = GameState::GetInstance();
    unsigned char partyOrder[4];
    __clear(partyOrder, 4);
    int orderCount = GetOwnPartyOrder_02011494((char*)gameState, partyOrder);
    inn->guestCount_3c3_ = 0;
    for (int i = 0; i < orderCount; i++) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[i]);
        if (member != NULL) {
            struct Struct_ov003_0215e1ec* status = *(struct Struct_ov003_0215e1ec**)((char*)member + 0x130);
            int currHP = status->currHP_4_;
            if (currHP > 0) {
                inn->guests_3c4_[inn->guestCount_3c3_++] = partyOrder[i];
            }
        }
    }
}
