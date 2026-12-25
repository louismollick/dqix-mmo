#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Memory/SignedAllocator.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
struct PartyMember_0205faf4_11;
struct PartyMemberData_0207d300;

struct Struct_0207ccf0_4 {
    char unknown_0_[0x2c];
    struct ItemTable_0201099c_10* pItemTable_2c_;
};

struct ItemData_0201099c_9 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 21;
    unsigned int isStoredInBag_b_1_ : 1;
};

extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void* LoadItemContextItemTable_0207d6dc(SafeAllocator* itemContext, int itemIds, int itemIdCount);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int IsNPCCompanion_02061bd8(struct PartyMember_0205faf4_11* partyMember);
extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" int CountHeldItems_02083960(struct PartyMemberData_0207d300* memberData);
extern "C" int AddItemToPartyMember_0207ccf0(struct Struct_0207ccf0_4* itemContext, int itemId, int count, int memberIndex, int isBagAllowed, int isOverflowToHeldItems, int arg6);
extern "C" int AddItemToBagThenHeldItems_0207cf30(struct Struct_0207ccf0_4* itemContext, int itemId, int count, int isOverflowToHeldItems);
extern "C" void AddItemToEquipmentBag_0207d134(struct Struct_0207ccf0_4* itemContext, int itemId, int count);
extern "C" int AddItemToImportantBag_0207d200(struct Struct_0207ccf0_4* itemContext, short itemId, int count);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern AllocatorUnion gMainHeap_02114e20;

static inline int inline_0207d300(struct ItemData_0201099c_9* arg0) {
    return arg0->category_8_0_ <= 7;
}

// USA: AddItem_0207d300
extern "C" ARM int AddItem_0207d300(struct Struct_0207ccf0_4* itemContext, short itemId, short count, int isAliveRequired) {
    int hasLoadedItemTable = 0;
    if (itemContext->pItemTable_2c_ == NULL) {
        LoadItemContextItemTable_0207d6dc((SafeAllocator*)itemContext, (int)&itemId, 1);
        hasLoadedItemTable = 1;
    }
    int result = -1;
    struct ItemData_0201099c_9* item = FindItemData_020dedd0(itemContext->pItemTable_2c_, itemId);
    if (item == NULL) {
        result = -2;
    } else if (inline_0207d300(item) != 0) {
        AddItemToEquipmentBag_0207d134(itemContext, itemId, count);
        result = 3;
    } else if (item->category_8_0_ == 9) {
        AddItemToImportantBag_0207d200(itemContext, itemId, count);
        result = 5;
    } else if (item->isStoredInBag_b_1_) {
        if (AddItemToBagThenHeldItems_0207cf30(itemContext, itemId, count, 0) != 0) {
            result = 2;
        }
    } else {
        GameState* gameState = GameState::GetInstance();
        char* party = (char*)GetParty_02010828(gameState);
        unsigned char i;
        for (i = 0; i < *(unsigned char*)(party + 0xf7c); i++) {
            int memberIndex = *(signed char*)(party + i + 0xf78);
            GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
            if (partyMemberBase == NULL) {
                continue;
            }
            if (IsNPCCompanion_02061bd8((struct PartyMember_0205faf4_11*)partyMemberBase) != 0) {
                continue;
            }
            if (isAliveRequired != 0) {
                if ((int)*(unsigned short*)(*(char**)((char*)partyMemberBase + 0x130) + 4) <= 0) {
                    continue;
                }
                char* currentStats = *(char**)((char*)partyMemberBase + 0x138);
                if (currentStats != NULL && *(unsigned short*)currentStats == 0) {
                    continue;
                }
            }
            unsigned char* memberData = func_02053c6c((unsigned char*)partyMemberBase);
            if (memberData == NULL) {
                continue;
            }
            while (count != 0) {
                if (CountHeldItems_02083960((struct PartyMemberData_0207d300*)memberData) == 8) {
                    break;
                }
                result = AddItemToPartyMember_0207ccf0(itemContext, itemId, 1, memberIndex, 0, 0, 0);
                if (result != 0) {
                    break;
                }
                count = (short)(count - 1);
            }
        }
        if (count > 0) {
            if (AddItemToBagThenHeldItems_0207cf30(itemContext, itemId, count, 0) != 0) {
                result = 2;
            }
        }
    }
    if (hasLoadedItemTable) {
        SafeAllocator* allocator = (SafeAllocator*)itemContext;
        SignedAllocatorHeader* block = allocator->GetSignedAllocator();
        allocator->Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
        itemContext->pItemTable_2c_ = NULL;
    }
    return result;
}
