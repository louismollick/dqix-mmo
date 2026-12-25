#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct ItemData_0201099c_9 { unsigned int unknown_0_[8]; };
struct ItemTable_0201099c_10 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[10];
    struct ItemData_0201099c_9* pItems_c_;
    unsigned char unknown_10_[4];
    unsigned char isSorted_14_;
};
struct PartyMemberData_02061c04_22 { unsigned char unknown_0_[0x454]; short heldItems_454_[8]; };
struct ItemBag_02061c04_23 { short* pItemIds_0_; signed char* pCounts_4_; short unknown_8_; };

extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" int func_020dddcc(void* arg0);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int RemoveItemFromBag_020a0a08(struct ItemBag_02061c04_23* bag, int itemId, int count);
extern "C" int func_020ddcbc(int arg0, int arg1, struct ItemTable_0201099c_10* arg2, int arg3);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void RemoveHeldItemByIndex_0208386c(struct PartyMemberData_02061c04_22* memberData, int index);

#if defined(jpn)
#define CONTAINER_0215a7b4 0x750
#define DIRTY_0215a7b4 0x22a8
#else
#define CONTAINER_0215a7b4 0x7ec
#define DIRTY_0215a7b4 0x2478
#endif

// USA: RemoveItemFromHolder_ov002_0215a7b4
extern "C" ARM void RemoveItemFromHolder_ov002_0215a7b4(char* menu, int holderIndex, int itemId, int heldItemIndex, unsigned char isConsumableOnly) {
    GameState* gameState = GameState::GetInstance();
    if (holderIndex == 4) {
        if (isConsumableOnly != 0) {
            struct ItemData_0201099c_9* item = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(menu + CONTAINER_0215a7b4), itemId);
            if (item != 0) {
                func_020dddcc(item);
            }
        } else {
            void* bag = GetParty_02010828(gameState);
            RemoveItemFromBag_020a0a08((struct ItemBag_02061c04_23*)bag, itemId, 1);
        }
        *(unsigned char*)(menu + DIRTY_0215a7b4) = 1;
        return;
    }
    if (isConsumableOnly != 0) {
        func_020ddcbc(holderIndex, heldItemIndex, (struct ItemTable_0201099c_10*)(menu + CONTAINER_0215a7b4), 0);
    } else {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, holderIndex);
        if (member == 0) return;
        {
            int memberData = func_02053c6c((unsigned char*)member);
            RemoveHeldItemByIndex_0208386c((struct PartyMemberData_02061c04_22*)memberData, (signed char)heldItemIndex);
        }
    }
    *(unsigned char*)(menu + DIRTY_0215a7b4) = 1;
}
