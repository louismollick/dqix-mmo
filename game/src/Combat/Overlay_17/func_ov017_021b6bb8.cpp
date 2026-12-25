#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
struct ItemBag_0207cf30_4;
extern "C" int AddItemToBag_020a095c(struct ItemBag_0207cf30_4* bag, int itemId, int count);

// USA: AddPartyMemberHeldItemsToBag_ov017_021b6bb8
extern "C" ARM void AddPartyMemberHeldItemsToBag_ov017_021b6bb8(int partyMemberIndex) {
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
    if (partyMember == NULL) {
        return;
    }

    char* memberData = (char*)func_02053c6c((unsigned char*)partyMember);
    unsigned char i = 0;
    while (i < 8) {
        char* itemSlot = memberData + i * 2 + 0x400;
        short itemId = *(short*)(itemSlot + 0x54);
        if (itemId > 0) {
            AddItemToBag_020a095c((struct ItemBag_0207cf30_4*)party, itemId, 1);
        }
        i = (i + 1) & 0xff;
    }
}
