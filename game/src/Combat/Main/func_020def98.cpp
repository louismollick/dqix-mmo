#include <globaldefs.h>

#include "Memory/SafeAllocator.h"

struct ItemData_0201099c_9 {
    void* unknown_0_;
    void* pName_4_;
    unsigned char unknown_8_[0x18];
};

struct ItemData_0208358c_2 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    unsigned short unknown_14_;
    unsigned short unknown_16_;
    short itemId_18_;
    unsigned short unknown_1a_;
    unsigned short unknown_1c_;
};

struct Struct_020de5b0_2 {
    unsigned short count_0_;
    unsigned short unknown_2_0_ : 15;
    unsigned short unknown_3_7_ : 1;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    int unknown_8_;
    ItemData_0208358c_2* pItems_c_;
};

struct Struct_020def98;
struct Struct_020def98_2;
struct ItemData_02083508_2;

typedef int (*Type_020de5fc)(ItemData_0201099c_9*);

extern "C" int GetItemDataId_020de56c(void*);
extern "C" ItemData_0201099c_9* BinarySearchItemTable_020de650(Struct_020de5b0_2* itemTable, int key, Type_020de5fc getKey);
extern "C" int func_020df618(SafeAllocator*, void*, Struct_020def98*, void**, int, Struct_020def98*);
extern "C" int func_020df6cc(void*, Struct_020def98_2*, int, Struct_020def98_2*);
extern "C" void CopyItemData_020836e4(ItemData_0208358c_2* dst, ItemData_0208358c_2* src);
extern "C" void InitItemData_020de1d4(ItemData_02083508_2*);

static inline void SwapEntries_020def98(ItemData_0208358c_2* firstEntry, ItemData_0208358c_2* secondEntry) {
    ItemData_0208358c_2 savedEntry = *firstEntry;
    CopyItemData_020836e4(firstEntry, secondEntry);
    CopyItemData_020836e4(secondEntry, &savedEntry);
}

// USA: FillItemTableByIds_020def98
extern "C" ARM int FillItemTableByIds_020def98(SafeAllocator* allocator, Struct_020de5b0_2* itemTable,
    Struct_020de5b0_2* fileTable, short* itemIds, short itemIdCount) {
    if (!itemTable || !fileTable || !itemIds || !itemIdCount) return 0;
    ItemData_0208358c_2* item = itemTable->pItems_c_;
    if (!fileTable->pItems_c_) return 0;
    if (allocator && !item) {
        int requestedCount = itemIdCount;
        int foundItemCount = 0;
        int foundEquipCount = 0;
        short* idCursor = itemIds;
        for (int i = 0; i < requestedCount; i++, idCursor++) {
            int searchedItemId = *idCursor;
            if (searchedItemId < 0) continue;
            ItemData_0201099c_9* foundItem = BinarySearchItemTable_020de650(fileTable, searchedItemId, (Type_020de5fc)GetItemDataId_020de56c);
            if (!foundItem) continue;
            int isRepeatedId = 0;
            short* earlierId = itemIds;
            for (int j = 0; j < i; j++, earlierId++) {
                if (*earlierId == searchedItemId) { isRepeatedId = 1; break; }
            }
            if (isRepeatedId) continue;
            foundItemCount++;
            if (foundItem->unknown_0_) foundEquipCount++;
        }
        item = (ItemData_0208358c_2*)allocator->Allocate((foundItemCount + requestedCount) * 32);
        itemTable->count_0_ = foundItemCount;
        itemTable->unknown_2_0_ = (unsigned short)foundEquipCount;
        itemTable->pItems_c_ = item;
    }
    if (!item) return 0;
    int filledCount;
    int i;
    int slotCount = itemIdCount;
    itemTable->unknown_4_ = slotCount;
    itemTable->unknown_6_ = itemTable->unknown_2_0_;
    void* nextEquipRecord = allocator ? item + slotCount : NULL;
    itemTable->unknown_2_0_ = 0;
    filledCount = 0;
    short* slotIdCursor = itemIds;
    for (i = 0; i < slotCount; i++, slotIdCursor++) {
        short slotItemId = *slotIdCursor;
        ItemData_0201099c_9* fileItem = NULL;
        if (slotItemId >= 0) fileItem = BinarySearchItemTable_020de650(fileTable, slotItemId, (Type_020de5fc)GetItemDataId_020de56c);
        if (!fileItem) {
            if (!allocator) { item++; filledCount++; }
            continue;
        }
        if (allocator) {
            int isAlreadyCopied = 0;
            short* precedingId = itemIds;
            for (int j = 0; j < i; j++, precedingId++) {
                if (*precedingId == slotItemId) { isAlreadyCopied = 1; break; }
            }
            if (isAlreadyCopied) continue;
            func_020df618(allocator, itemTable, (Struct_020def98*)item, &nextEquipRecord, (int)fileTable, (Struct_020def98*)fileItem);
        } else {
            func_020df6cc(itemTable, (Struct_020def98_2*)item, (int)fileTable, (Struct_020def98_2*)fileItem);
        }
        if (filledCount >= slotCount) break;
        item++;
        filledCount++;
    }
    itemTable->count_0_ = filledCount;
    itemTable->unknown_3_7_ = 0;
    if (allocator && itemTable->count_0_ >= 2) {
        const Struct_020de5b0_2* sortedTable = itemTable;
        if (sortedTable != NULL) {
            int sortCount = sortedTable->count_0_;
            if (sortedTable->pItems_c_ != NULL && sortCount != 0) {
                int forwardIndex;
                ItemData_0208358c_2* previousItem;
                ItemData_0208358c_2* backwardItem;
                int lastBackwardSwap;
                ItemData_0208358c_2* forwardItem;
                int lastForwardSwap;
                int backwardIndex;
                int upperBound;
                int lowerBound;
                lowerBound = 0;
                upperBound = sortCount - 1;
                for (;;) {
                    lastForwardSwap = -1;
                    forwardItem = sortedTable->pItems_c_ + lowerBound;
                    for (forwardIndex = lowerBound; forwardIndex < upperBound; forwardIndex++) {
                        if (forwardItem[0].itemId_18_ > forwardItem[1].itemId_18_) {
                            lastForwardSwap = forwardIndex;
                            SwapEntries_020def98(forwardItem, forwardItem + 1);
                        }
                        forwardItem++;
                    }
                    if (lastForwardSwap == -1) break;
                    upperBound = lastForwardSwap;
                    lastBackwardSwap = -1;
                    backwardItem = sortedTable->pItems_c_ + upperBound;
                    for (backwardIndex = upperBound; backwardIndex > lowerBound; backwardIndex--) {
                        previousItem = backwardItem - 1;
                        if (previousItem->itemId_18_ > backwardItem->itemId_18_) {
                            lastBackwardSwap = backwardIndex;
                            ItemData_0208358c_2 swappedItemCopy = *backwardItem;
                            CopyItemData_020836e4(backwardItem, previousItem);
                            CopyItemData_020836e4(previousItem, &swappedItemCopy);
                        }
                        backwardItem = previousItem;
                    }
                    if (lastBackwardSwap == -1) break;
                    lowerBound = lastBackwardSwap;
                }
            }
        }
    }
    int slotEnd = itemTable->unknown_4_;
    ItemData_0208358c_2* emptyItem = itemTable->pItems_c_ + itemTable->count_0_;
    for (i = itemTable->count_0_; i < slotEnd; i++, emptyItem++) InitItemData_020de1d4((ItemData_02083508_2*)emptyItem);
    return 1;
}
