#include <globaldefs.h>

extern "C" void* GetEquipmentBagItemIds_0207c5f8(unsigned char* bag, unsigned int category);
extern "C" signed short GetEquipmentBagCapacity_0207c620(unsigned char* bag, unsigned int category);

// USA: GetNthEquipmentBagItemId_0207c6b8
extern "C" ARM int GetNthEquipmentBagItemId_0207c6b8(unsigned char* bag, unsigned int category, int itemIndex) {
    signed short* itemIds = (signed short*)GetEquipmentBagItemIds_0207c5f8(bag, category);
    if (itemIds == NULL) {
        return -1;
    }
    signed short heldCount;
    heldCount = 0;
    int capacity = GetEquipmentBagCapacity_0207c620(bag, category);
    for (unsigned int i = 0; i < (unsigned int)capacity; i++) {
        signed short itemId = *itemIds;
        if (itemId > 0) {
            if (itemIndex == heldCount) {
                return itemId;
            }
            heldCount++;
        }
        itemIds++;
    }
    return -1;
}
