#include <globaldefs.h>

extern "C" int GetInventoryItemByID(void* arg0, int arg1, int arg2);

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);

#define CONTAINER_02157500 0x3ec + 0x400

// USA: func_ov002_02157500
extern "C" ARM int func_ov002_02157500(char* arg0, int arg1, int arg2) {
    int var0 = GetInventoryItemByID(arg0, arg1, arg2);
    if (var0 < 0) {
        return 0;
    }
    struct ItemData_0201099c_9* var1 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(arg0 + CONTAINER_02157500), var0);
    if (var1 != NULL) {
        unsigned int var2 = *(unsigned int*)((char*)var1 + 8);
        return (int)((var2 << 16) >> 30);
    }
    return 0;
}
