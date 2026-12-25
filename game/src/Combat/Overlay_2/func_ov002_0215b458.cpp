#include "GameState/GameState.h"
#include "std_library_functions.h"
#include <globaldefs.h>

struct ItemBag_020a0b8c;
struct Struct_020a0bcc;
struct Struct_020a095c;
struct ItemBag_0207cf30_4;
struct Struct_ov002_0215b2c8;
struct ItemTable_0201099c_10;
struct TextWindowManager_0205d81c;
extern "C" int CountUsedBagSlots_020a0b8c(struct ItemBag_020a0b8c *bag);
extern "C" void func_020a0bcc(struct Struct_020a0bcc *arg0);
extern "C" int FindBagItemSlot_020a0af4(struct Struct_020a095c *bag, int itemId);
extern "C" void AddItemToBag_020a095c(struct ItemBag_0207cf30_4 *bag, int itemId, int count);
extern "C" void ResetItemSortOrder_ov023_021e1518(void *sortList);
extern "C" void func_ov023_021e1474(struct Struct_ov002_0215b2c8 *arg0,
                                                                                              struct ItemTable_0201099c_10 *arg1);
extern "C" void func_ov023_021e1870(void *arg0, void *arg1, int arg2, int arg3, int arg4);
extern "C" void func_ov023_021e1814(void *arg0, void *arg1, int arg2, int arg3, int arg4);
struct Struct_ov002_0215b458_4 {
    char unknown_0_[0xc5];
    unsigned char flags_c5_;
};
extern "C" struct Struct_ov002_0215b458_4 *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);
extern "C" int GetInventoryItemByID(char *arg0, int arg1, int arg2);
extern "C" void SetCursorIndex_0205d7a0(void *windowManager, int index);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);

struct Struct_ov002_0215b458 {
    char unknown_0_[0x18];
    short itemId_18_;
};
struct Struct_ov002_0215b458_2 {
    struct Struct_ov002_0215b458_2 *pNext_0_;
    struct Struct_ov002_0215b458 *pItem_4_;
};
struct Struct_ov002_0215b458_3 {
    short *pItemIds_0_;
    signed char *pCounts_4_;
};

// USA: SortBagItems_ov002_0215b458
extern "C" ARM void SortBagItems_ov002_0215b458(char *menu, int isSelectionKept) {
    GameState *gameState;
    char *sortListBase;
    int selectedItemId;
    short *itemIds;
    struct Struct_ov002_0215b458_3 *bag;
    int usedSlotCount;
    signed char *itemCounts;
    struct Struct_ov002_0215b458_2 *entry;
    gameState    = GameState::GetInstance();
    bag = (struct Struct_ov002_0215b458_3 *) GetParty_02010828(gameState);
    selectedItemId   = GetInventoryItemByID(menu, *(short *) (menu + 0x1b00 + 0xe8), *(signed char *) (menu + 0x1c00 + 0x20));
    itemIds  = bag->pItemIds_0_;
    itemCounts  = bag->pCounts_4_;
    usedSlotCount = CountUsedBagSlots_020a0b8c((struct ItemBag_020a0b8c *) bag);
    if (usedSlotCount == 0) return;

    sortListBase = menu + 4;
    ResetItemSortOrder_ov023_021e1518(sortListBase + 0x800);
    func_ov023_021e1474(
        (struct Struct_ov002_0215b2c8 *) (sortListBase + 0x800), (struct ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400));
    if (*(unsigned char *) (menu + 0x2000 + 0x48d) == 2) {
        func_ov023_021e1870(sortListBase + 0x800, (void *) 1, -1, -1, 0);
        *(unsigned char *) (menu + 0x2000 + 0x48d) = 1;
    } else {
        func_ov023_021e1814(sortListBase + 0x800, (void *) 1, -1, -1, 0);
        *(unsigned char *) (menu + 0x2000 + 0x48d) = 2;
    }
    memset(*(void **) (menu + 0x2000 + 0x534), 0, 0x140);
    memset(*(void **) (menu + 0x2000 + 0x538), 0, 0xa0);
    memcpy(*(void **) (menu + 0x2000 + 0x534), itemIds, usedSlotCount * 2);
    memcpy(*(void **) (menu + 0x2000 + 0x538), itemCounts, usedSlotCount);
    func_020a0bcc((struct Struct_020a0bcc *) bag);

    for (entry = *(struct Struct_ov002_0215b458_2 **) (sortListBase + 0x800); entry != NULL; entry = entry->pNext_0_) {
        struct Struct_ov002_0215b458 *item = entry->pItem_4_;
        if (item == NULL) continue;
        short itemId = item->itemId_18_;
        for (short i = 0; i < usedSlotCount; i++) {
            if (itemId == (*(short **) (menu + 0x2000 + 0x534))[i]) {
                AddItemToBag_020a095c((struct ItemBag_0207cf30_4 *) bag, itemId,
                                                                  (*(signed char **) (menu + 0x2000 + 0x538))[i]);
                break;
            }
        }
    }

    if (selectedItemId >= 0 && isSelectionKept) {
        int slot = FindBagItemSlot_020a0af4((struct Struct_020a095c *) bag, selectedItemId);
        if (slot >= 0) {
            *(short *) (menu + 0x1b00 + 0xe8) = slot;
            SetCursorIndex_0205d7a0(menu + 0x2c8 + 0xc00, slot);
            struct Struct_ov002_0215b458_4 *textWindow =
                FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 5);
            if (textWindow != NULL) {
                textWindow->flags_c5_ &= ~2;
            }
        }
    }
    RebuildMenuWindowText_ov002_0215b9a4(menu, 5, 0);
}
