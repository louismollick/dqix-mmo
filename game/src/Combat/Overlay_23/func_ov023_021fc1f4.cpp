#include <globaldefs.h>

extern "C" void InitMenuObjectBase_ov023_021f6ed8(void*);
struct ItemSortList_ov002_0215505c_2;
extern "C" void ClearItemSortList_ov023_021e1318(ItemSortList_ov002_0215505c_2* sortList);

// USA: InitMenuItemSortList_ov023_021fc1f4
extern "C" ARM int InitMenuItemSortList_ov023_021fc1f4(void* menuItemSortList, void* menu, short id, short heapId) {
    InitMenuObjectBase_ov023_021f6ed8(menuItemSortList);
    *(unsigned short*)((char*)menuItemSortList + 0x4) = 0x12;
    *(unsigned short*)((char*)menuItemSortList + 0x6) = id;
    *(unsigned short*)((char*)menuItemSortList + 0x8) = heapId;
    ClearItemSortList_ov023_021e1318((ItemSortList_ov002_0215505c_2*)((char*)menuItemSortList + 0x20));
    return 1;
}
