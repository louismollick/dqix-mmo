#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
enum { Enum_ov003_02179f34_4096 = 0xf7c };
enum { Enum_ov003_02179f34_2204 = 0x818 };
#else
enum { Enum_ov003_02179f34_4096 = 0x1000 };
enum { Enum_ov003_02179f34_2204 = 0x89c };
#endif

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" unsigned char GetEquipmentMenuBagCategory_0207ca94(int categoryIndex);
extern "C" short CountUsedEquipmentBagSlots_0207c638(void* bag, unsigned int category);
extern "C" int func_02053c6c(unsigned char* arg0);
struct PartyMemberData_0207d300;
extern "C" int CountHeldItems_02083960(struct PartyMemberData_0207d300* memberData);
struct ItemBag_020a0b8c;
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c* bag);

// USA: CountShopSellListItems_ov003_02179f34
extern "C" ARM int CountShopSellListItems_ov003_02179f34(char* shop) {
    int itemCount = 0;
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    short sellKindTextId = *(short*)(shop + Enum_ov003_02179f34_4096 + 0xc);
    void* menuLayout = *(void**)(shop + Enum_ov003_02179f34_2204);

    if (sellKindTextId == 0x77) {
        short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, 0x1d);
        short categoryIndex = (short)(*(short*)(shop + Enum_ov003_02179f34_4096 + 0x12) - firstSelectableTextId);
        unsigned char category = GetEquipmentMenuBagCategory_0207ca94(categoryIndex);
        itemCount = CountUsedEquipmentBagSlots_0207c638((char*)party + 0x1d4, category);
    } else {
        signed char memberIndex = *(signed char*)(shop + Enum_ov003_02179f34_4096 + 0x43);
        int isMemberChosen = itemCount;
        if (memberIndex >= 0) {
            isMemberChosen = (memberIndex <= 3) ? 1 : 0;
        }
        if (isMemberChosen) {
            GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
            if (member != 0) {
                int memberData = func_02053c6c((unsigned char*)member);
                itemCount = (short)CountHeldItems_02083960((struct PartyMemberData_0207d300*)memberData);
            }
        } else {
            itemCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c*)party);
        }
    }
    return itemCount;
}
