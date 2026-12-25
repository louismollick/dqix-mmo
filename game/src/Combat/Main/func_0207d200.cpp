#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Memory/SignedAllocator.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);

extern "C" void* LoadItemContextItemTable_0207d6dc(SafeAllocator* itemContext, int itemIds, int itemIdCount);
extern "C" void* GetParty_02010828(GameState* gameState);

struct ItemBag_0207cf30_4;
extern "C" int AddItemToBag_020a095c(struct ItemBag_0207cf30_4* bag, int itemId, int count);

extern "C" void RecordObtainedItem_0207cc18(void* itemContext, struct ItemData_0201099c_9* item);

extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

extern AllocatorUnion gMainHeap_02114e20;

struct Struct_0207ccf0_4 {
    char unknown_0_[0x2c];
    struct ItemTable_0201099c_10* pItemTable_2c_;
    void* pItemName_30_;
};

// USA: AddItemToImportantBag_0207d200
extern "C" ARM int AddItemToImportantBag_0207d200(struct Struct_0207ccf0_4* itemContext, short itemId, int count) {
    int hasLoadedItemTable = 0;
    if (itemContext->pItemTable_2c_ == NULL) {
        LoadItemContextItemTable_0207d6dc((SafeAllocator*)itemContext, (int)&itemId, 1);
        hasLoadedItemTable = 1;
    }
    int isAdded = 0;
    struct ItemData_0201099c_9* item = FindItemData_020dedd0(itemContext->pItemTable_2c_, itemId);
    if (item != NULL) {
        GameState* gameState = GameState::GetInstance();
        char* importantBag = (char*)GetParty_02010828(gameState) + 0xe04;
        isAdded = AddItemToBag_020a095c((struct ItemBag_0207cf30_4*)importantBag, itemId, count);
        if (isAdded) {
            RecordObtainedItem_0207cc18(itemContext, item);
            itemContext->pItemName_30_ = *(void**)((char*)item + 4);
        }
    }
    if (hasLoadedItemTable) {
        SafeAllocator* allocator = (SafeAllocator*)itemContext;
        SignedAllocatorHeader* block = allocator->GetSignedAllocator();
        allocator->Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
        itemContext->pItemTable_2c_ = NULL;
    }
    return isAdded;
}
