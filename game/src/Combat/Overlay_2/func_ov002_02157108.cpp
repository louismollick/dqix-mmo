#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void* GetParty_02010828(GameState* gameState);

struct ItemBag_020a0b8c;
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c* bag);
extern "C" int func_02053c6c(unsigned char* arg0);
struct PartyMemberData_0207d300;
extern "C" int CountHeldItems_02083960(struct PartyMemberData_0207d300* memberData);

// USA: CountItemsInHolder_ov002_02157108
extern "C" ARM int CountItemsInHolder_ov002_02157108(void* menu, int holder) {
    GameState* gameState = GameState::GetInstance();
    int itemCount = 0;
    if (holder == 5) {
        void* importantBag = (char*)GetParty_02010828(gameState) + 0xe04;
        itemCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c*)importantBag);
    } else if (holder == 4) {
        void* bag = GetParty_02010828(gameState);
        itemCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c*)bag);
    } else {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, holder);
        if (member != NULL) {
            int memberData = func_02053c6c((unsigned char*)member);
            itemCount = CountHeldItems_02083960((struct PartyMemberData_0207d300*)memberData);
        }
    }
    return itemCount;
}
