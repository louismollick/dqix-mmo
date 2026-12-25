#include <globaldefs.h>

struct ItemTable_020deb08 {
    unsigned short count_0_;
    unsigned short unknown_2_;
    unsigned short slotCount_4_;
};

// USA: GetItemTableSlotCount_020deb08
extern "C" ARM short GetItemTableSlotCount_020deb08(struct ItemTable_020deb08* itemTable) {
    int count = itemTable->count_0_;
    int slotCount = itemTable->slotCount_4_;
    return count > slotCount ? count : slotCount;
}
