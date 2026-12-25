#include <globaldefs.h>

struct ItemTable_020de574_2 {
    unsigned char unknown_0_[0x10];
    int nameText_10_;
};

struct ItemData_020de574 {
    unsigned char unknown_0_[4];
    int pName_4_;
};

// USA: ResolveItemNamePointer_020de574
extern "C" ARM int ResolveItemNamePointer_020de574(ItemTable_020de574_2 *itemTable, ItemData_020de574 *itemData) {
    int hasNoName = 1;
    int nameOffset = (int)((char *)itemData->pName_4_ - (char *)0);
    if (nameOffset != -1) {
        if (itemTable->nameText_10_ != 0) {
            hasNoName = 0;
        }
    }
    itemData->pName_4_ = hasNoName ? 0 : itemTable->nameText_10_ + nameOffset;
    return 1;
}
